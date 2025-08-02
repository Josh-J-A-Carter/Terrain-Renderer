#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glm/vec3.hpp>

#include <glm/glm.hpp>

const glm::vec3 UP { 0, 1, 0 };
const glm::vec3 FORWARD { 0, 0, -1 };
const glm::vec3 RIGHT { 1, 0, 0 };

class Transform {
    private:
        glm::vec3 scale { 1, 1, 1 };
        glm::vec3 position {};
        glm::vec3 rotation {};

        glm::vec3 upVec { UP };
        glm::vec3 forwardVec { FORWARD };
        glm::vec3 rightVec { RIGHT };

        void updateRotation();

    public:
        glm::vec3 getPosition() { return position; }
        void setPosition(glm::vec3 newPos) { position = newPos; }
        void translate(glm::vec3 delta) { position += delta; }

        glm::vec3 getRotation() { return rotation; }
        void setRotation(glm::vec3 newRotation);
        void rotate(glm::vec3 delta);

        glm::vec3 getScale() { return scale; }
        void setScale(glm::vec3 newScale) { scale = newScale; }

        glm::vec3 up() { return upVec; };
        glm::vec3 forward() { return forwardVec; };
        glm::vec3 right() { return rightVec; };

        glm::mat4 getModelMatrix();
};

#endif