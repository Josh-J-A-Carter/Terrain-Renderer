#ifndef MESH_H
#define MESH_H

#include <vector>

class Application;

class Mesh {
    private:
        unsigned int VAO, VBO, EBO;
        unsigned int num_indices;

        void setup(float vertices[], unsigned int num_vertices,
             unsigned int indices[], unsigned int num_indices,
             std::vector<int> attributes);

    public:
        Mesh(float vertices[], unsigned int num_vertices,
             unsigned int indices[], unsigned int num_indices,
             std::vector<int> attributes) {
            setup(vertices, num_vertices, indices, num_indices, attributes);
        }

        void draw(Application*);
};

#endif