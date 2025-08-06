#ifndef TERRAIN_H
#define TERRAIN_H

#include <vector>

#include <glm/glm.hpp>

#include <experimental/random>

#include "object.h"
#include "component.h"
#include "ref.h"
#include "terrain_chunk.h"

class Application;
class Transform;

const int NO_RELOAD_RADIUS = 1;

class Terrain : public Component {

    private:
        ref<Transform> playerTransform {};
        std::vector<Object*> chunks {};

        std::vector<glm::vec3> colors {
            { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 },
            { 1, 1, 0 }, { 0, 1, 1 }, { 1, 0, 1 },
            { 1, 1, 1 }, { 0, 0, 0 }, { 0.5, 0.5, 0.5 },
            { 0.5, 1, 0.5 }, { 1, 1, 0.5 }, { 0.5, 1, 1 },
            { 1, 0.5, 1 }, { 1, 0.5, 0.5 }, { 0.5, 0.5, 1 },
            { 0.5, 0, 0.5 }, { 0.5, 0.5, 0 }, { 1, 0.5, 0 },
            { 0.5, 1, 0 }, { 1, 0, 0.5 }, { 0.5, 0, 1 }
        };

        int radius {};

        // Index of the central chunk, in the vector "chunks"
        int central_chunk {};

        void updateChunks();
        glm::ivec3 worldToChunkPos(glm::vec3);

    public:
        Terrain(int radius, ref<Transform> playerTransform) {
            this->radius = radius;
            this->playerTransform = playerTransform;

            int num_chunks { (2 * radius - 1) * (2 * radius - 1) };
            central_chunk = num_chunks / 2;

            for (int chunk = 0 ; chunk < num_chunks ; chunk += 1) {
                int row = chunk / (2 * radius - 1);
                int col = chunk % (2 * radius - 1);

                int x = (row - radius + 1) * MESH_SIZE;
                int y = 0;
                int z = (col - radius + 1) * MESH_SIZE;

                Object* obj = new Object({ new TerrainChunk(colors[std::experimental::randint(0, static_cast<int>(colors.size()))]) });
                obj->getTransform()->setPosition({ x, y, z });
                chunks.push_back(obj);
            }
        }

        void start(Application*) override;
        void render(Application*) override;
        void run(Application*) override;
};

#endif