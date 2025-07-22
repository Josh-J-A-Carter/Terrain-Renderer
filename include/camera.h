#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>

#include "component.h"

class Camera : public Component {
    float fov { 45.0f };
    float aspect { 16.0f / 9.0f };
    
    float near { 0.1f };
    float far { 100.0f };

    public:
        glm::mat4 getViewMatrix();
        
        glm::mat4 getProjectionMatrix();

};

#endif