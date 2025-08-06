#ifndef TERRAIN_CHUNK_H
#define TERRAIN_CHUNK_H

#include <glm/glm.hpp>

#include "component.h"

class Application;

const int MESH_SIZE = 32;

class TerrainChunk : public Component {

    private:
        static bool static_instantiated;
        static unsigned int VAO, VBO, EBO;
        const static unsigned int num_vertices { (MESH_SIZE + 1) * (MESH_SIZE + 1) };
        const static unsigned int num_indices { 6 * MESH_SIZE * MESH_SIZE };

        glm::vec3 color {};

    public:
        TerrainChunk(glm::vec3 color) : color { color } {}

        void start(Application*) override;
        void render(Application*) override;
};

#endif