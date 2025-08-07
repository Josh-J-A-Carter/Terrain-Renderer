#include "app.h"

#ifdef __EMSCRIPTEN__
#   include <emscripten.h>
#   include <emscripten/html5.h>
#   include <SDL.h>
#else
#   include <SDL2/SDL.h>
#endif

#include <chrono>
#include <thread>

#include <glad/glad.h>

#include "input.h"
#include "shader.h"
#include "camera.h"
#include "mesh.h"
#include "renderer.h"
#include "terrain.h"
#include "player_movement.h"


void Application::start() {
    // Create SDL window
    SDL_Surface* screenSurface = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);

    SDL_DisplayMode DM;
    SDL_GetCurrentDisplayMode(0, &DM);
    window_width = DM.w;
    window_height = DM.h;

    window = SDL_CreateWindow(
        "Basic Renderer",
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        window_width, window_height,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL
    );

    SDL_Renderer* renderer = SDL_GetRenderer(window);
    SDL_RenderSetLogicalSize(renderer, LOGICAL_WIDTH, LOGICAL_HEIGHT);
    
    if (!window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Set up OpenGL
    SDL_GLContext openGL_context;
    openGL_context = SDL_GL_CreateContext(window);

    if (!openGL_context) {
        printf("OpenGL context could not be created! SDL_Error: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
        printf("GLAD could not be initialised! SDL_Error: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    glViewport(0, 0, window_width, window_height);

    Shader* defaultShader = new Shader(ShaderID::DEFAULT);
    defaultShader->initialise("shaders/default.vs", "shaders/default.fs");
    shaders.push_back(defaultShader);

    Shader* terrainShader = new Shader(ShaderID::TERRAIN);
    terrainShader->initialise("shaders/terrain.vs", "shaders/terrain.fs");
    shaders.push_back(terrainShader);

    Shader* rngShader = new Shader(ShaderID::RNG);
    rngShader->initialise("shaders/rng.vs", "shaders/rng.fs");
    shaders.push_back(rngShader);

    // Scene
    Object* player { new Object({ new Camera(), new PlayerMovement() }) };
    player->getTransform()->setPosition(glm::vec3(0.0f, 1.0f, 3.0f));
    objects.push_back(player);

    Object* terrain { new Object({ new Terrain(3, player->getTransform()) })};
    objects.push_back(terrain);

    cam = player->findComponent<Camera>();
    transform = player->getTransform();

    float vertices[] = {
        0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.5f,  // top right
        0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 1.0f,  // bottom right
        -0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f, // bottom left
        -0.5f,  0.5f, 0.0f, 0.5f, 0.0f, 0.5f  // top left
    };

    unsigned int indices[] { 0, 1, 3,     1, 2, 3 };

    Mesh* quad = new Mesh(
        vertices, 4,
        indices, 6,
        { 3, 3 }
    );

    Object* obj1 { new Object({ new Renderer(quad, ShaderID::DEFAULT, {}) })};
    obj1->getTransform()->setScale({ 20, 20, 20 });
    obj1->getTransform()->translate({ 0, 0.5f, 0 });
    objects.push_back(obj1);

    float v[] = {
        1.0f,  1.0f, 0.0f, 1.0f, 1.0f,  // top right
        1.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // bottom right
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, // bottom left
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,  // top left
    };

    Mesh* quaduv = new Mesh(
        v, 4,
        indices, 6,
        { 3, 2 }
    );

    objects.push_back(new Object({ new Renderer(quaduv, ShaderID::RNG, {}) }));
    
    for (Object* obj : objects) obj->start(this);

    time_began = std::chrono::high_resolution_clock::now();
    time_now = 0;
    time_delta = 0;

}

void Application::run() {
    input.update();
    quitting = input.isQuitting();

    // Calculate delta time
    std::chrono::duration<double> now = std::chrono::high_resolution_clock::now() - time_began;

    time_delta = now.count() - time_now;
    time_now = now.count();

    SDL_WarpMouseInWindow(window, window_width / 2, window_height / 2);
    SDL_SetRelativeMouseMode(SDL_TRUE);
    
    for (Object* obj : objects) obj->run(this);
}

void Application::render() {
    int width;
    int height;
    
    SDL_GetWindowSize(window, &width, &height);
    
    window_width = width;
    window_height = height;
    glViewport(0, 0, window_width, window_height);
    
    glClearColor(0.3f, 0.4f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_DEPTH_TEST);
    glCullFace(GL_BACK);

    setActiveShader(ShaderID::DEFAULT);
    activeShader->setUniform("mat_view", cam->getViewMatrix());
    activeShader->setUniform("mat_proj", cam->getProjectionMatrix());

    for (Object* obj : objects) obj->render(this);

    SDL_GL_SwapWindow(window);

    // Sleep until it's time for the next frame (based on desired frame rate)
    std::chrono::duration<double> now = std::chrono::high_resolution_clock::now() - time_began;
    double frame_time = now.count() - time_now;
    double rest_time = expected_frame_time - frame_time;
    if (rest_time > 0) {
        int rest_time_ms = static_cast<int>(rest_time * 1000);
        std::this_thread::sleep_for(std::chrono::milliseconds(rest_time_ms));
    }
}

void Application::destroy() {
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Application::setActiveShader(ShaderID identifier) {
    if (activeShader != nullptr && activeShader->getIdentifier() == identifier) return;

    for (Shader* shader : shaders) {
        if (shader->getIdentifier() == identifier) {
            activeShader = shader;
            activeShader->use();
            activeShader->setUniform("mat_view", cam->getViewMatrix());
            activeShader->setUniform("mat_proj", cam->getProjectionMatrix());
            return;
        }
    }
}
