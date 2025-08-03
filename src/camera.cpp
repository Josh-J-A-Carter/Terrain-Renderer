#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "ref.h"
#include "transform.h"
#include "camera.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/rotate_vector.hpp>


#include <iostream>

glm::mat4 Camera::getViewMatrix() {
    return glm::lookAt(transform->getPosition(), transform->getPosition() + facing, transform->up());
}

glm::mat4 Camera::getProjectionMatrix() {
    glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, near, far);

    return proj;
}

void Camera::rotate(glm::vec2 delta) {
    delta.x *= -1;

    if (abs(rot.x + delta.x) > 80) {
        delta.x = 0;
    }

    rot += delta;

    transform->rotate({ 0, delta.y, 0 });
    facing = glm::rotate(transform->forward(), glm::radians(rot.x), -transform->right());
}
