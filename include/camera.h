#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>

#include "component.h"

class Camera : public Component {
    float fov { 60.0f };
    float aspect { 16.0f / 9.0f };
    
    float near { 0.3f };
    float far { 500.0f };

    glm::vec3 facing { 0, 0, -1 };
    glm::vec2 rot {};

    public:
        glm::mat4 getViewMatrix();
        
        glm::mat4 getProjectionMatrix();

        void rotate(glm::vec2);
};

#endif