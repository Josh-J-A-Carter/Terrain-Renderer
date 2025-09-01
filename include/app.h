#ifndef APP_H
#define APP_H

#include "shader.h"
#include "object.h"
#include "camera.h"
#include "ref.h"
#include "input.h"

#include <iostream>
#include <vector>
#include <chrono>

struct SDL_Window;
enum ShaderID;

const int LOGICAL_WIDTH = 1920;
const int LOGICAL_HEIGHT = 1080;

class Application {
    private:
        bool quitting {};
        bool unfocused {};

        SDL_Window* window {};
        int window_width {};
        int window_height {};

        std::vector<Shader*> shaders {};
        Shader* activeShader { nullptr };
        Input input {};

        std::vector<Object*> objects {};
        Object* postprocessor {};

        ref<Camera> cam {};
        ref<Transform> transform {};

        std::chrono::high_resolution_clock::time_point time_began;
        double time_now;
        double time_delta;

        double expected_frame_time { 1 / 60.0 };

    public:
        ~Application() {
            destroy();

            for (Object* obj : objects) delete obj;
        }

        void start();
        void run();
        void render();
        void destroy();

        Input* getInput() { return &input; }

        bool isQuitting() { return quitting; }

        bool getUnfocused() { return unfocused; }
        void setUnfocused(bool f) { unfocused = f; }
        
        SDL_Window* getWindow() { return window; }

        void setActiveShader(ShaderID);
        Shader* getActiveShader() { return activeShader; }

        double deltaTime() { return time_delta; }
        double time() { return time_now; }
        double expectedFrameTime() { return expected_frame_time; }

        int width() { return window_width; }
        int height() { return window_height; }

};

#endif