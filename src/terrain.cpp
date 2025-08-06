#include "app.h"
#include "transform.h"
#include "terrain.h"
#include "terrain_chunk.h"

#include <stdlib.h>

#include <vector>

void Terrain::start(Application* app) {
    for (Object* chunk : chunks) chunk->start(app);
}

void Terrain::render(Application* app) {
    for (Object* chunk : chunks) chunk->render(app);
}

void Terrain::run(Application* app) {
    updateChunks();
    
    for (Object* chunk : chunks) chunk->run(app);
}

void Terrain::updateChunks() {
    // Has the player moved sufficiently from the center of chunks that they need to be reloaded?
    glm::ivec3 p_pos { worldToChunkPos(playerTransform->getPosition()) };
    glm::ivec3 c_pos { worldToChunkPos(chunks[central_chunk]->getTransform()->getPosition()) };

    glm::ivec3 diff { p_pos - c_pos };

    if ( abs(diff.x) <= NO_RELOAD_RADIUS && abs(diff.z) <= NO_RELOAD_RADIUS) return;

    // We've moved far enough to reload chunks
    for (int chunk = 0 ; chunk < chunks.size() ; chunk += 1) {
        int row = chunk / (2 * radius - 1);
        int col = chunk % (2 * radius - 1);

        int x = (p_pos.x + row - radius + 1) * MESH_SIZE;
        int y = 0;
        int z = (p_pos.z + col - radius + 1) * MESH_SIZE;

        chunks[chunk]->getTransform()->setPosition({ x, y, z });
    }
}

glm::ivec3 Terrain::worldToChunkPos(glm::vec3 worldPos) {
    int px = static_cast<int>(worldPos.x);
    int pz = static_cast<int>(worldPos.z);
    if (px >= 0) px = (px + MESH_SIZE / 2) / MESH_SIZE;
    else px = (px - MESH_SIZE / 2) / MESH_SIZE;

    if (pz >= 0) pz = (pz + MESH_SIZE / 2) / MESH_SIZE;
    else pz = (pz - MESH_SIZE / 2) / MESH_SIZE;

    return { px, 0, pz };
}
