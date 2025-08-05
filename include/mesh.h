#ifndef MESH_H
#define MESH_H

#include <glm/glm.hpp>

#include "component.h"

class Application;

class Mesh : public Component {
    // TODO: Use instancing

    protected:
        unsigned int VAO, VBO, EBO;
        unsigned int num_vertices;

    public:
        void start(Application*) override;
        void render(Application*) override;
};

#endif