#ifndef MESH_H
#define MESH_H

class Application;

class Mesh {
    private:
        unsigned int VAO, VBO, EBO;
        unsigned int num_vertices;
        unsigned int num_indices;

        void setup(float vertices[], unsigned int indices[]);

    public:
        Mesh(float vertices[], unsigned int indices[], unsigned int num_vertices, unsigned int num_indices) {
            this->num_vertices = num_vertices;
            this->num_indices = num_indices;

            setup(vertices, indices);
        }

        void draw(Application*);
};

#endif