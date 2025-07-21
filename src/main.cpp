#include <iostream>
#include <fstream>
#include <string>

#include <SDL2/SDL.h>

#include <glad/glad.h>

//Screen dimension constants
int SCREEN_WIDTH;
int SCREEN_HEIGHT;

const int LOGICAL_WIDTH = 1920;
const int LOGICAL_HEIGHT = 1080;

std::string read_file(std::string name) {
    std::ifstream file { name };

    std::string text {};
    std::string line {};

    while (std::getline(file, line)) {
        text += line + "\n";
    }

    file.close();
    return text;
}

int main(int argc, char** args) {
    // Create SDL window
    SDL_Window* window = NULL;
    SDL_Surface* screenSurface = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    SDL_DisplayMode DM;
    SDL_GetCurrentDisplayMode(0, &DM);
    SCREEN_WIDTH = DM.w;
    SCREEN_HEIGHT = DM.h;

    int window_width = SCREEN_WIDTH;
    int window_height = SCREEN_HEIGHT;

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

    int success {};
    char info[512];

    // Vertex shader
    std::string vert_shader_src = read_file("shaders/shader.vs");
    const char* vert_shader_src_arr { vert_shader_src.c_str() };
    
    unsigned int vert_shader;
    vert_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vert_shader, 1, &vert_shader_src_arr, NULL);
    glCompileShader(vert_shader);

    glGetShaderiv(vert_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512];
        glGetShaderInfoLog(vert_shader, 512, NULL, info);
        printf("Failed to compile vert shader; %s\n", info);
        exit(EXIT_FAILURE);
    }

    // Fragment shader
    std::string frag_shader_src = read_file("shaders/shader.fs");
    const char* frag_shader_src_arr { frag_shader_src.c_str() };

    unsigned int frag_shader;
    frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(frag_shader, 1, &frag_shader_src_arr, NULL);
    glCompileShader(frag_shader);
    glGetShaderiv(frag_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512];
        glGetShaderInfoLog(frag_shader, 512, NULL, info);
        printf("Failed to compile frag shader; %s\n", info);
        exit(EXIT_FAILURE);
    }
    
    unsigned int program;
    program = glCreateProgram();
    glAttachShader(program, vert_shader);
    glAttachShader(program, frag_shader);
    glLinkProgram(program);
    glDeleteShader(vert_shader);
    glDeleteShader(frag_shader);
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char info[512];
        glGetProgramInfoLog(program, 512, NULL, info);
        printf("Failed to link shaders; %s\n", info);
        exit(EXIT_FAILURE);
    }
    
    glUseProgram(program);
    
    unsigned int status = glGetError();
    if (status) {
        printf("OpenGL Error, with code %d\n", status);
    }

    // Give vertex data to GPU
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f,  0.5f, 0.0f
    };

    
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    // Game loop
    SDL_Event e;
    bool quit = false;
    while (quit == false) {
        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(VAO);
        // glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_SHORT, (void*)0);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        SDL_GL_SwapWindow(window);

        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quit = true;
        }

        int width;
        int height;

        SDL_GetWindowSize(window, &width, &height);

        window_width = width;
        window_height = height;
        glViewport(0, 0, window_width, window_height);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}
