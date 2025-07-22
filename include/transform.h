#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm/vec3.hpp>

class Transform {
    private:
        glm::vec3 position {};
        glm::vec3 rotation {};

    public:
        glm::vec3 getPosition() { return position; }
        void setPosition(glm::vec3 newPos) { position = newPos; }
        void translate(glm::vec3 delta) { position += delta; }

        glm::vec3 getRotation() { return rotation; }
        void setRotation(glm::vec3 newRotation) { rotation = newRotation; }        
        void rotate(glm::vec3 delta) { rotation += delta; }
};

#endif