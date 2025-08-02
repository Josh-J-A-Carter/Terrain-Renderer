#ifndef APP_H
#define APP_H

#include "shader.h"
#include "object.h"
#include "camera.h"
#include "ref.h"

#include <iostream>
#include <vector>

struct SDL_Window;

const int LOGICAL_WIDTH = 1920;
const int LOGICAL_HEIGHT = 1080;

class Application {
    private:
        bool quitting {};
        SDL_Window* window {};
        int window_width {};
        int window_height {};

        Shader shader {};

        std::vector<Object*> objects {};

        // Object player {
        //     {
        //         new Camera()
        //     }
        // };

        ref<Camera> cam {};
        ref<Transform> transform {};

    public:
        ~Application() {
            destroy();
        }

        void start();
        void run();
        void render();
        void destroy();

        bool isQuitting() { return quitting; }
        
        SDL_Window* getWindow() { return window; }
        Shader* getActiveShader() { return &shader; }

};

#endif