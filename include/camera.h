#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>

class Camera {
    glm::vec3 pos {};
    glm::vec3 rotation {};

    float fov { 45.0f };
    float aspect { 16.0f / 9.0f };
    
    float near { 0.1f };
    float far { 100.0f };

    public:
    
        glm::mat4 getViewMatrix();
        
        glm::mat4 getProjectionMatrix();

        glm::vec3 getPosition() { return pos; }

        void setPosition(glm::vec3 newPos) { pos = newPos; }

        void translate(glm::vec3 translation) { pos += translation; }
};

#endif