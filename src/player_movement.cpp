#include "app.h"
#include "player_movement.h"
#include "camera.h"

#include <iostream>

void PlayerMovement::start(Application* app) {
    camera = object->findComponent<Camera>();
}

void PlayerMovement::run(Application* app) {
    
    Input* input = app->getInput();

    float dt = static_cast<float>(app->deltaTime());
    float ex = static_cast<float>(app->expectedFrameTime());

    int mouseX, mouseY;
    if (input->mouseMovement(&mouseX, &mouseY)) {
#ifdef __EMSCRIPTEN__
        float sens =  0.05f * dt / ex;
#else
        float sens =  0.25f * dt / ex;
#endif
        camera->rotate({ - mouseY * sens, -mouseX * sens });
    }
    
    float speed = 7.5f * 0.05f * dt / ex;
    if (input->keyDown(SDL_SCANCODE_W)) transform->translate(speed * transform->forward());
    else if (input->keyDown(SDL_SCANCODE_S)) transform->translate(-speed * transform->forward());

    if (input->keyDown(SDL_SCANCODE_D)) transform->translate(speed * transform->right());
    else if (input->keyDown(SDL_SCANCODE_A)) transform->translate(-speed * transform->right());

    if (input->keyDown(SDL_SCANCODE_SPACE)) transform->translate(speed * transform->up());
    else if (input->keyDown(SDL_SCANCODE_LSHIFT)) transform->translate(-speed * transform->up());
}

