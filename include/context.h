#ifndef CONTEXT_H
#define CONTEXT_H

struct SDL_Window;
class Object;
class Transform;

struct Context {
    private:
        SDL_Window* window {};
        Object* currentObject {};

    public:
        Context(SDL_Window* window) : window { window } {}

        SDL_Window* getWindow() { return window; }

        void setCurrentObject(Object* obj) { currentObject = obj; }

        template <typename Comp>
        Comp* findComponent();
};

#endif