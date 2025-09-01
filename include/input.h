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

        bool mouse_motion {};
        Sint32 mouse_motion_x {}, mouse_motion_y {};

        bool mouse_click {};
        Uint8 mouse_click_type {};

        const Uint8* currentState {};
        const Uint8* previousState {};
        bool allocated {};
        int numkeys {};

    public:
        void update() {
            mouse_motion = false;
            mouse_click = false;

            SDL_Event evt;

            while (SDL_PollEvent(&evt)) {
                if (evt.type == SDL_QUIT) quitting = true;

                if (evt.type == SDL_MOUSEMOTION) {
                    mouse_motion_x = evt.motion.xrel;
                    mouse_motion_y = evt.motion.yrel;
                    mouse_motion = true;
                }

                if (evt.type == SDL_MOUSEBUTTONDOWN) {
                    mouse_click_type = evt.button.button;
                    mouse_click = true;
                }
            }

            if (allocated) {
                memcpy((void*) previousState, (void*) currentState, numkeys * sizeof(Uint8));

                const Uint8* state = SDL_GetKeyboardState(NULL);
                memcpy((void*) currentState, (void*) state, numkeys * sizeof(Uint8));
            }
            
            if (!allocated) {
                const Uint8* state = SDL_GetKeyboardState(&numkeys);
                currentState = (Uint8*) malloc(numkeys * sizeof(Uint8));
                previousState = (Uint8*) malloc(numkeys * sizeof(Uint8));
                allocated = true;
            }
        }

        bool isQuitting() { return quitting; }

        bool keyDown(SDL_Scancode code) {
            return (previousState[code] == false) && (currentState[code] == true);
        }

        bool key(SDL_Scancode code) {
            return currentState[code] == true;
        }

        bool keyUp(SDL_Scancode code) {
            return (previousState[code] == true) && (currentState[code] == false);
        }

        bool mouseMotion(int* x, int* y) {
            *x = mouse_motion_x;
            *y = mouse_motion_y;
            return mouse_motion;
        }

        bool mouseClick(Uint8* type) {
            *type = mouse_click_type;
            return mouse_click;
        }
};

#endif