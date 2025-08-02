#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "app.h"
#include "ref.h"
#include "transform.h"
#include "mesh.h"

#include <iostream>

#include <vector>

void Mesh::start(Application* app) {
    float vertices[] = {
        0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.5f,  // top right
        0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 1.0f,  // bottom right
        -0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f, // bottom left
        -0.5f,  0.5f, 0.0f, 0.5f, 0.0f, 0.5f  // top left 
    };

    std::vector<unsigned int> indices {
        0, 1, 3,
        1, 2, 3
    };

    num_vertices = indices.size();
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, num_vertices * sizeof(indices), indices.data(), GL_STATIC_DRAW); 
}

void Mesh::render(Application* app) {
    app->getActiveShader()->setUniform("mat_modl", transform->getModelMatrix());

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, num_vertices, GL_UNSIGNED_INT, 0);
}
