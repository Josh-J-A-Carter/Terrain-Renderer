#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include <glm/glm.hpp>

#include "component.h"
#include "ref.h"

class Application;
class Camera;

class PlayerMovement : public Component {
    private:
        ref<Camera> camera {};

    public:
        void start(Application*) override;
        void run(Application*) override;
};

#endif