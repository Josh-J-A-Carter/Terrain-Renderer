#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "app.h"
#include "ref.h"
#include "transform.h"
#include "terrain_chunk.h"

#include <iostream>

#include <vector>

bool TerrainChunk::static_instantiated;
unsigned int TerrainChunk::VAO, TerrainChunk::VBO, TerrainChunk::EBO;
const unsigned int TerrainChunk::num_vertices;

void TerrainChunk::start(Application* app) {
    // Only set up VAO, VBO, EBO once
    if (static_instantiated) return;

    // Create the vertex array
    float vertices[num_vertices * 3];

    for (int vert = 0 ; vert < num_vertices ; vert += 1) {
        int x = vert % (MESH_SIZE + 1) - MESH_SIZE / 2;
        int y = 0;
        int z = vert / (MESH_SIZE + 1) - MESH_SIZE / 2;

        vertices[3 * vert + 0] = x;
        vertices[3 * vert + 1] = y;
        vertices[3 * vert + 2] = z;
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

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW); 

    static_instantiated = true;
}

void TerrainChunk::render(Application* app) {
    app->getActiveShader()->setUniform("mat_modl", transform->getModelMatrix());
    app->getActiveShader()->setUniform("terrain_color", color);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, num_indices, GL_UNSIGNED_INT, 0);
}
