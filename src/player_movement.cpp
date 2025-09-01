#include "app.h"
#include "player_movement.h"
#include "camera.h"

#include <iostream>

void PlayerMovement::start(Application* app) {
    camera = object->findComponent<Camera>();
}

void PlayerMovement::run(Application* app) {
    
    Input* input = app->getInput();

    static bool escaped = false;

    // Have focus
    if (!escaped && !app->getUnfocused()) {
        SDL_WarpMouseInWindow(app->getWindow(), app->width() / 2, app->height() / 2);
        SDL_SetRelativeMouseMode(SDL_TRUE);

        float dt = static_cast<float>(app->deltaTime());
        float ex = static_cast<float>(app->expectedFrameTime());

        int mouseX, mouseY;
        if (input->mouseMotion(&mouseX, &mouseY)) {
    #ifdef __EMSCRIPTEN__
            float sens =  0.05f * dt / ex;
    #else
            float sens =  0.25f * dt / ex;
    #endif
            camera->rotate({ -mouseY * sens, -mouseX * sens });
        }
        
        float speed = 7.5f * 0.05f * dt / ex;
        if (input->key(SDL_SCANCODE_W)) transform->translate(speed * transform->forward());
        else if (input->key(SDL_SCANCODE_S)) transform->translate(-speed * transform->forward());

        if (input->key(SDL_SCANCODE_D)) transform->translate(speed * transform->right());
        else if (input->key(SDL_SCANCODE_A)) transform->translate(-speed * transform->right());

        if (input->key(SDL_SCANCODE_SPACE)) transform->translate(speed * transform->up());
        else if (input->key(SDL_SCANCODE_LSHIFT)) transform->translate(-speed * transform->up());
    }

    // Don't have focus
    else {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    // Clicking back onto the window should return focus
    // Don't need this for Emscripten as the JS code takes care of this
    #ifndef __EMSCRIPTEN__
        Uint8 mouse_click;
        if (input->mouseClick(&mouse_click) && mouse_click == SDL_BUTTON_LEFT) {
            escaped = false;
        }
    #endif
    }

#ifndef __EMSCRIPTEN__
    if (input->keyDown(SDL_SCANCODE_ESCAPE)) escaped = !escaped;
#else
    // The browser & JS code will take care of telling the application where focus is.
#endif
}

