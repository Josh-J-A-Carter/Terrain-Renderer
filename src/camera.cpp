#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "ref.h"
#include "transform.h"
#include "camera.h"

#include <iostream>

glm::mat4 Camera::getViewMatrix() {
    return glm::lookAt((transform)->getPosition(), (transform)->getPosition() + (transform)->forward(), (transform)->up());
}

glm::mat4 Camera::getProjectionMatrix() {
    glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, near, far);

    return proj;
}
