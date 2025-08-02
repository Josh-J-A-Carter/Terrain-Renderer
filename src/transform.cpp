#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include <glm/gtx/rotate_vector.hpp>

#include "transform.h"



void Transform::updateRotation() {
    // Apply yaw to (new) forward vector
    forwardVec = glm::rotate(FORWARD, glm::radians(rotation.y), UP);
    
    // Get (new) perpendicular right vector
    rightVec = glm::cross(forwardVec, UP);

    // Apply pitch to forward vector
    forwardVec = glm::rotate(forwardVec, glm::radians(rotation.x), rightVec);

    // Apply roll to right vector
    rightVec = glm::rotate(rightVec, glm::radians(rotation.z), forwardVec);

    // Finally, compute the up vector using fact that it's orthogonal
    upVec = glm::cross(forwardVec, rightVec);

    // Not sure exactly what I did wrong but let's do this
    rightVec *= -1;
}

void Transform::setRotation(glm::vec3 newRotation) {
    rotation = newRotation;

    updateRotation();
}

void Transform::rotate(glm::vec3 delta) {
    rotation += delta;

    updateRotation();
}

glm::mat4 Transform::getModelMatrix() {
    glm::mat4 model_matrix { 1.0f };

    model_matrix = glm::scale(model_matrix, scale);

    model_matrix = glm::translate(model_matrix, position);

    model_matrix = glm::rotate(model_matrix, glm::radians(rotation.x), { 1, 0, 0 });
    model_matrix = glm::rotate(model_matrix, glm::radians(rotation.y), { 0, 1, 0 });
    model_matrix = glm::rotate(model_matrix, glm::radians(rotation.z), { 0, 0, 1 });

    return model_matrix;
}