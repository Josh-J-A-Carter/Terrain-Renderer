#include <glad/glad.h>

#include <vector>

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "app.h"
#include "mesh.h"

void Mesh::setup(float vertices[], unsigned int num_vertices,
             unsigned int indices[], unsigned int num_indices,
             std::vector<int> attributes) {

    this->num_indices = num_indices;
    
    // How many floats does a given vertex use?
    unsigned int vertex_size {};
    for (int attrib = 0 ; attrib < attributes.size() ; attrib += 1) vertex_size += attributes[attrib];
    
    // VAO, VBO
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertex_size * num_vertices * sizeof(vertices[0]), vertices, GL_STATIC_DRAW);
    
    // Set up all the attributes
    int stride = vertex_size * sizeof(float);
    int offset { 0 };
    for (int attrib = 0 ; attrib < attributes.size() ; attrib += 1) {
        glVertexAttribPointer(attrib, attributes[attrib], GL_FLOAT, GL_FALSE, stride, (void*) (offset * sizeof(float)));
        glEnableVertexAttribArray(attrib);
        offset += attributes[attrib];
    }

    // Indices
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, num_indices * sizeof(indices[0]), indices, GL_STATIC_DRAW);
}

void Mesh::draw(Application* app) {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, num_indices, GL_UNSIGNED_INT, 0);
}
