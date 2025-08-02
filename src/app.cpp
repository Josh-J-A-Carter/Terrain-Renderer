#include "app.h"

#ifdef __EMSCRIPTEN__
#   include <emscripten.h>
#   include <emscripten/html5.h>
#   include <SDL.h>
#else
#   include <SDL2/SDL.h>
#endif

#include <glad/glad.h>

#include "shader.h"
#include "camera.h"
#include "mesh.h"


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

    shader.initialise("shaders/shader.vs", "shaders/shader.fs");
    shader.use();

    // Scene
    Object* player { new Object({ new Camera() }) };
    player->getTransform()->setPosition(glm::vec3(0.0f, 0.0f, 3.0f));
    objects.push_back(player);

    cam = player->findComponent<Camera>();
    transform = player->getTransform();

    Object* mesh { new Object({ new Mesh() })};
    objects.push_back(mesh);

    for (Object* obj : objects) obj->start(this);
}

void Application::run() {
    SDL_Event evt;

    while (SDL_PollEvent(&evt)) {
        if (evt.type == SDL_QUIT) quitting = true;

        if (evt.type == SDL_MOUSEMOTION) {
            transform->rotate({ evt.motion.yrel * 0.1f, evt.motion.xrel * 0.1f, 0 });
        }
    }

    SDL_WarpMouseInWindow(window, window_width / 2, window_height / 2);
    SDL_SetRelativeMouseMode(SDL_TRUE);

    const Uint8* state = SDL_GetKeyboardState(NULL);

    float speed = 0.005f;

    if (state[SDL_SCANCODE_W]) transform->translate(speed * transform->forward());
    else if (state[SDL_SCANCODE_S]) transform->translate(-speed * transform->forward());

    if (state[SDL_SCANCODE_D]) transform->translate(speed * transform->right());
    else if (state[SDL_SCANCODE_A]) transform->translate(-speed * transform->right());

    if (state[SDL_SCANCODE_SPACE]) transform->translate(speed * transform->up());
    else if (state[SDL_SCANCODE_LSHIFT]) transform->translate(-speed * transform->up());

    
    for (Object* obj : objects) obj->run(this);
}

void Application::render() {
    int width;
    int height;
    
    SDL_GetWindowSize(window, &width, &height);
    
    window_width = width;
    window_height = height;
    glViewport(0, 0, window_width, window_height);
    
    glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    shader.use();

    shader.setUniform("mat_view", cam->getViewMatrix());
    shader.setUniform("mat_proj", cam->getProjectionMatrix());

    for (Object* obj : objects) obj->render(this);

    SDL_GL_SwapWindow(window);
}

void Application::destroy() {
    SDL_DestroyWindow(window);
    SDL_Quit();
}
