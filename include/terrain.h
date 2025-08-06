#ifndef TERRAIN_H
#define TERRAIN_H

#include <vector>

#include "object.h"
#include "component.h"
#include "ref.h"
#include "terrain_chunk.h"

class Application;
class Transform;

class Terrain : public Component {

    private:
        ref<Transform> playerTransform {};
        std::vector<Object*> chunks {};

        int radius {};

    public:
        Terrain(int radius, ref<Transform> playerTransform) {
            this->radius = radius;
            this->playerTransform = playerTransform;

            int num_chunks { (2 * radius - 1) * (2 * radius - 1) };
            for (int chunk = 0 ; chunk < num_chunks ; chunk += 1) {
                int row = chunk / (2 * radius - 1);
                int col = chunk % (2 * radius - 1);

                int x = (row - radius / 2) * MESH_SIZE;
                int y = 0;
                int z = (col - radius / 2) * MESH_SIZE;

                Object* obj = new Object({ new TerrainChunk() });
                obj->getTransform()->setPosition({ x, y, z });
                chunks.push_back(obj);
            }
        }

        void start(Application*) override;
        void render(Application*) override;
        void run(Application*) override;
};

#endif