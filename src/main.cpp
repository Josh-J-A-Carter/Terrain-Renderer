#include <string>

#include <iostream>
// #include <thread>
// #include <chrono>

#ifdef __EMSCRIPTEN__
#   include <emscripten.h>
#   include <emscripten/html5.h>
#   include <SDL.h>
#else
#   include <SDL2/SDL.h>
#endif

#include "app.h"


Application app {};

void loop(void*);

int main(int argc, char** args) {

    app.start();

#ifdef __EMSCRIPTEN__
    int fps = 0;
    emscripten_set_main_loop_arg(loop, nullptr, fps, true);
#else
    loop(nullptr);
#endif

    return EXIT_SUCCESS;
}


#ifdef __EMSCRIPTEN__

void loop(void* _) {
    app.run();

    app.render();
}

#else

void loop(void* _) {
    bool quit = false;
    while (quit == false) {
        app.run();
        app.render();
        quit = app.isQuitting();
    }
}

#endif
