#ifndef CONTEXT_H
#define CONTEXT_H

#include "ref.h"

struct SDL_Window;
class Object;
class Transform;

struct Context {
    private:
        SDL_Window* window {};
        ref<Object> currentObject {};

    public:
        Context(SDL_Window* window) : window { window } {}

        SDL_Window* getWindow() { return window; }

        void setCurrentObject(ref<Object> obj) { currentObject = obj; }

        // template <typename Comp>
        // Comp* findComponent();
};

#endif