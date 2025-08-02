#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include <glm/glm.hpp>

#include "component.h"
#include "ref.h"


class Application;

class PlayerMovement : public Component {

    public:
        void run(Application*) override;
};

#endif