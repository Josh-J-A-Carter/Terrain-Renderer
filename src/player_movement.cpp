#include "app.h"
#include "player_movement.h"

void PlayerMovement::run(Application* app) {
    
    Input* input = app->getInput();

    int mouseX, mouseY;
    if (input->mouseMovement(&mouseX, &mouseY)) {
        transform->rotate({ -mouseY * 0.1f, -mouseX * 0.1f, 0 });
    }
    
    float speed = 0.005f;
    if (input->keyDown(SDL_SCANCODE_W)) transform->translate(speed * transform->forward());
    else if (input->keyDown(SDL_SCANCODE_S)) transform->translate(-speed * transform->forward());

    if (input->keyDown(SDL_SCANCODE_D)) transform->translate(speed * transform->right());
    else if (input->keyDown(SDL_SCANCODE_A)) transform->translate(-speed * transform->right());

    if (input->keyDown(SDL_SCANCODE_SPACE)) transform->translate(speed * transform->up());
    else if (input->keyDown(SDL_SCANCODE_LSHIFT)) transform->translate(-speed * transform->up());
}

