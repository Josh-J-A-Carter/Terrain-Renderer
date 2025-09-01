#ifndef TERRAIN_H
#define TERRAIN_H

#include <vector>
#include <tuple>
#include <string>

#include <glm/glm.hpp>

#include "ref.h"
#include "mesh.h"
#include "fbo.h"

class Application;
class Transform;
class Object;

const int NO_RELOAD_RADIUS = 1;
const int MESH_SIZE = 128;
const float VERTEX_SPACING = 0.125;

class Terrain : public Component {

    private:
        ref<Transform> playerTransform {};
        std::vector<Object*> chunks {};

        unsigned int seed { 12345 };

        std::vector<std::tuple<std::string, GLenum, Object*>> noise_maps {};

        Mesh* chunkMesh {};
        int radius {};

        // Index of the central chunk, in the vector "chunks"
        int central_chunk {};

        void updateChunks(Application*);
        void refreshMaps(Application*);
        glm::ivec3 worldToChunkPos(glm::vec3);

        void generateChunks();
        void generateMesh();

    public:
        Terrain(int radius, ref<Transform> playerTransform) {
            this->radius = radius;
            this->playerTransform = playerTransform;

            generateMesh();
            generateChunks();
        }

        ~Terrain() {
            for (Object* chunk : chunks) delete chunk;
            delete chunkMesh;
        }

        void start(Application*) override;
        void render(Application*) override;
        void run(Application*) override;
};

#endif