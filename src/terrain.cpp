#include "app.h"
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
    for (Object* chunk : chunks) chunk->run(app);
}
