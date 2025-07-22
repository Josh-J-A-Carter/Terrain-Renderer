#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "transform.h"

#include "camera.h"

glm::mat4 Camera::getViewMatrix() {
    // glm::mat4 view = glm::mat4(1.0f);
    // view = glm::translate(view, transform->getPosition());
    // return view;

    return glm::lookAt(transform->getPosition(), transform->getPosition() + transform->forward(), transform->up());
}

glm::mat4 Camera::getProjectionMatrix() {
    glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, near, far);

    return proj;
}
