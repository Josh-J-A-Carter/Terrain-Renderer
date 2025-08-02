#ifndef INPUT_H
#define INPUT_H

#ifdef __EMSCRIPTEN__
#   include <SDL.h>
#else
#   include <SDL2/SDL.h>
#endif

struct Input {
    private:
        bool quitting {};

        bool mouseMotion {};
        Sint32 mouseMotionX {}, mouseMotionY {};
        const Uint8* keyboardState {};

    public:
        void update() {
            mouseMotion = false;

            SDL_Event evt;

            while (SDL_PollEvent(&evt)) {
                if (evt.type == SDL_QUIT) quitting = true;

                if (evt.type == SDL_MOUSEMOTION) {
                    mouseMotionX = evt.motion.xrel;
                    mouseMotionY = evt.motion.yrel;
                    mouseMotion = true;
                }
            }

            keyboardState = SDL_GetKeyboardState(NULL);
        }

        bool isQuitting() { return quitting; }
        bool keyDown(SDL_Scancode code) { return keyboardState[code]; }
        bool mouseMovement(int* x, int* y) {
            *x = mouseMotionX;
            *y = mouseMotionY;
            return mouseMotion;
        }
};

#endif