#include <cstdlib>
#include <tuple>

#include "app.h"
#include "terrain.h"
#include "object.h"
#include "transform.h"
#include "mesh.h"
#include "renderer.h"
#include "noise_generator.h"

#include <glad/glad.h>

#include <stdlib.h>

#include <vector>
#include <iostream>

void Terrain::start(Application* app) {
    refreshMaps(app);

    for (Object* chunk : chunks) chunk->start(app);
}

void Terrain::render(Application* app) {
    app->setActiveShader(ShaderID::TERRAIN);

    for (int index = 0 ; index < noise_maps.size() ; index += 1) {
        auto [name, texcoord, gen] = noise_maps[index];
        app->getActiveShader()->setUniform(name, index);
        gen->findComponent<NoiseGenerator>()->bindForReading(texcoord);
    }

    app->getActiveShader()->setUniform("chunk_radius", radius);

    for (int chunk = 0 ; chunk < chunks.size() ; chunk += 1) {
        int row = chunk / (2 * radius - 1);
        int col = chunk % (2 * radius - 1);

        app->getActiveShader()->setUniform("chunk_x", row);
        app->getActiveShader()->setUniform("chunk_z", col);

        chunks[chunk]->render(app);
    }
}

void Terrain::run(Application* app) {
    updateChunks(app);
    
    for (Object* chunk : chunks) chunk->run(app);
}

void Terrain::generateMesh() {
    const unsigned int num_vertices { (MESH_SIZE + 1) * (MESH_SIZE + 1) };
    const unsigned int num_indices { 6 * MESH_SIZE * MESH_SIZE };

    // Create the vertex array
    float* vertices { new float[num_vertices * 5] };

    for (int vert = 0 ; vert < num_vertices ; vert += 1) {
        int x = vert % (MESH_SIZE + 1) - MESH_SIZE / 2;
        int y = 0;
        int z = vert / (MESH_SIZE + 1) - MESH_SIZE / 2;

        // Divid by MESH_SIZE, not MESH_SIZE + 1,
        // otherwise the edges of the chunk won't be mapped to u = 1 and v = 1.
        float u = float(vert % (MESH_SIZE + 1)) / MESH_SIZE;
        float v = float(vert / (MESH_SIZE + 1)) / MESH_SIZE;

        vertices[5 * vert + 0] = x * VERTEX_SPACING;
        vertices[5 * vert + 1] = y * VERTEX_SPACING;
        vertices[5 * vert + 2] = z * VERTEX_SPACING;

        vertices[5 * vert + 3] = u;
        vertices[5 * vert + 4] = v;
    }

    // List vertices that form triangles
    unsigned int* indices { new unsigned int[num_indices] };
    
    for (int quad = 0 ; quad < MESH_SIZE * MESH_SIZE ; quad += 1) {
        // first triangle's indices
        // Note: we specify vertices clockwise
        int row = quad / MESH_SIZE;
        int col = quad % MESH_SIZE;
        int vert_index = row * (MESH_SIZE + 1) + col;

        indices[6 * quad + 0] = vert_index;
        indices[6 * quad + 1] = vert_index + 1;
        indices[6 * quad + 2] = vert_index + MESH_SIZE + 1;

        // second triangle's indices
        indices[6 * quad + 3] = vert_index + 1;
        indices[6 * quad + 4] = vert_index + MESH_SIZE + 2;
        indices[6 * quad + 5] = vert_index + MESH_SIZE + 1;
    }

    chunkMesh = new Mesh(
        // verts
        vertices, num_vertices,
        // indices
        indices, num_indices,
        // attributes - 3d pos + uv
        { 3, 2 }
    );


    ///// Noise maps

    // # of UNREPEATED vertices in combined mesh of all chunks
    // Use this to set up the height data FBO
    int vert_width = (2 * radius - 1) * MESH_SIZE + 1;

    std::srand(seed);

    noise_maps.push_back({
        "height_data", GL_TEXTURE0,
        new Object({ new NoiseGenerator(vert_width, vert_width, std::rand(), 0.5f, 0.5f, 0.4f) })
    });

    noise_maps.push_back({
        "amplitude_data", GL_TEXTURE1,
        new Object({ new NoiseGenerator(vert_width, vert_width, std::rand(), 0.5f, 1.0f, 0.5f) })
    });

    noise_maps.push_back({
        "moisture_data", GL_TEXTURE2,
        new Object({ new NoiseGenerator(vert_width, vert_width, std::rand(), 0.05f, 1.0f, 0.4f) })
    });
}

void Terrain::generateChunks() {

    int num_chunks { (2 * radius - 1) * (2 * radius - 1) };
    central_chunk = num_chunks / 2;

    for (int chunk = 0 ; chunk < num_chunks ; chunk += 1) {
        int row = chunk / (2 * radius - 1);
        int col = chunk % (2 * radius - 1);

        float x = (row - radius + 1) * MESH_SIZE * VERTEX_SPACING;
        float y = 0 * VERTEX_SPACING;
        float z = (col - radius + 1) * MESH_SIZE * VERTEX_SPACING;

        Object* obj = new Object({ new Renderer(chunkMesh, ShaderID::TERRAIN, {}) });
        
        obj->getTransform()->setPosition({ x, y, z });
        chunks.push_back(obj);
    }
}

void Terrain::updateChunks(Application* app) {
    // Has the player moved sufficiently from the center of chunks that they need to be reloaded?
    glm::ivec3 p_pos { worldToChunkPos(playerTransform->getPosition()) };
    glm::ivec3 c_pos { worldToChunkPos(chunks[central_chunk]->getTransform()->getPosition()) };

    glm::ivec3 diff { p_pos - c_pos };

    if ( abs(diff.x) <= NO_RELOAD_RADIUS && abs(diff.z) <= NO_RELOAD_RADIUS) return;

    // We've moved far enough to reload chunks
    for (int chunk = 0 ; chunk < chunks.size() ; chunk += 1) {
        int row = chunk / (2 * radius - 1);
        int col = chunk % (2 * radius - 1);

        float x = (p_pos.x + row - radius + 1) * MESH_SIZE * VERTEX_SPACING;
        float y = 0 * VERTEX_SPACING;
        float z = (p_pos.z + col - radius + 1) * MESH_SIZE * VERTEX_SPACING;

        chunks[chunk]->getTransform()->setPosition({ x, y, z });
    }

    refreshMaps(app);
}

void Terrain::refreshMaps(Application* app) {
    glm::ivec3 centre { worldToChunkPos(chunks[central_chunk]->getTransform()->getPosition()) };
    int diameter = 2 * radius - 1;

    for (int index = 0 ; index < noise_maps.size() ; index += 1) {
        auto [_name, _texcoord, gen] = noise_maps[index];
        ref<NoiseGenerator> generator = gen->findComponent<NoiseGenerator>();
        generator->storeUniform("chunk_diameter", diameter);
        generator->storeUniform("chunk_centre", glm::ivec2(centre.x, centre.z));
        generator->render(app);
    }
}

glm::ivec3 Terrain::worldToChunkPos(glm::vec3 worldPos) {
    int px = static_cast<int>(worldPos.x / VERTEX_SPACING);
    int pz = static_cast<int>(worldPos.z / VERTEX_SPACING);
    if (px >= 0) px = (px + MESH_SIZE / 2) / MESH_SIZE;
    else px = (px - MESH_SIZE / 2) / MESH_SIZE;

    if (pz >= 0) pz = (pz + MESH_SIZE / 2) / MESH_SIZE;
    else pz = (pz - MESH_SIZE / 2) / MESH_SIZE;

    return { px, 0, pz };
}
