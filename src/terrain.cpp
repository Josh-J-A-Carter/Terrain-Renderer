#include "app.h"
#include "transform.h"
#include "terrain.h"
#include "terrain_chunk.h"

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

    std::cout << "p: " << p_pos.x << ", " << p_pos.z << std::endl;

    glm::ivec2 c_pos { worldToChunkPos(chunks[central_chunk]->getTransform()->getPosition()) };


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
