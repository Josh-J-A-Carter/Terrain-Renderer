#include "app.h"
#include "terrain.h"
#include "object.h"
#include "transform.h"
#include "mesh.h"
#include "renderer.h"

#include <glad/glad.h>

#include <experimental/random>

#include <stdlib.h>

#include <vector>
#include <iostream>

void Terrain::start(Application* app) {
    refreshHeightData(app);

    for (Object* chunk : chunks) chunk->start(app);
}

void Terrain::render(Application* app) {
    app->setActiveShader(ShaderID::TERRAIN);
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, height_data_texture);
    app->getActiveShader()->setUniform("height_data", 0);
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
    float vertices[num_vertices * 5];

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
    unsigned int indices[num_indices];
    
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

    // Quad for rendering height data to
    float vert[] = {
        1.0f,  1.0f, 0.0f, 1.0f, 1.0f,  // top right
        1.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // bottom right
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, // bottom left
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,  // top left
    };

    unsigned int ind[] { 0, 1, 3,     1, 2, 3 };

    quadMesh = new Mesh(
        vert, 4,
        ind, 6,
        // 3d pos + uv
        { 3, 2 }
    );

    quad = new Object({ new Renderer(quadMesh, ShaderID::RNG, {}) });

    // Frame buffer + texture - for storing height data!
    glGenFramebuffers(1, &height_data_buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, height_data_buffer);

    glGenTextures(1, &height_data_texture);
    glBindTexture(GL_TEXTURE_2D, height_data_texture);
    distinct_vert_width = (2 * radius - 1) * MESH_SIZE + 1; // # of UNREPEATED vertices in combined mesh of all chunks
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, distinct_vert_width, distinct_vert_width, 0, GL_RGB, GL_UNSIGNED_BYTE, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, height_data_texture, 0);

    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Terrain::generateChunks() {
    const std::vector<glm::vec3> colors {
        { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 },
        { 1, 1, 0 }, { 0, 1, 1 }, { 1, 0, 1 },
        { 1, 1, 1 }, { 0, 0, 0 }, { 0.5, 0.5, 0.5 },
        { 0.5, 1, 0.5 }, { 1, 1, 0.5 }, { 0.5, 1, 1 },
        { 1, 0.5, 1 }, { 1, 0.5, 0.5 }, { 0.5, 0.5, 1 },
        { 0.5, 0, 0.5 }, { 0.5, 0.5, 0 }, { 1, 0.5, 0 },
        { 0.5, 1, 0 }, { 1, 0, 0.5 }, { 0.5, 0, 1 }
    };


    int num_chunks { (2 * radius - 1) * (2 * radius - 1) };
    central_chunk = num_chunks / 2;

    for (int chunk = 0 ; chunk < num_chunks ; chunk += 1) {
        int row = chunk / (2 * radius - 1);
        int col = chunk % (2 * radius - 1);

        float x = (row - radius + 1) * MESH_SIZE * VERTEX_SPACING;
        float y = 0 * VERTEX_SPACING;
        float z = (col - radius + 1) * MESH_SIZE * VERTEX_SPACING;

        glm::vec3 color = colors[std::experimental::randint(0, (int) colors.size())];
        Object* obj = new Object({ new Renderer(chunkMesh, ShaderID::TERRAIN, color) });

        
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

    refreshHeightData(app);
}

void Terrain::refreshHeightData(Application* app) {
    glViewport(0, 0, distinct_vert_width, distinct_vert_width);
    glBindFramebuffer(GL_FRAMEBUFFER, height_data_buffer);
    glm::ivec3 chunk_centre { worldToChunkPos(chunks[central_chunk]->getTransform()->getPosition()) };
    app->setActiveShader(ShaderID::RNG);
    app->getActiveShader()->setUniform("chunk_diameter", 2 * radius - 1);
    app->getActiveShader()->setUniform("chunk_centre", glm::ivec2(chunk_centre.x, chunk_centre.z));
    quad->render(app);
    glViewport(0, 0, app->width(), app->height());
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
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
