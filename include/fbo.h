#ifndef FBO_H
#define FBO_H

#include <glad/glad.h>
#include <glm/glm.hpp>

class Mesh;
class Object;
class Application;

class FBO {
    static Mesh* quadMesh;
    static Object* quad;
    static bool initialised;

    static void initialiseStatic();
    void initialiseInstance();

    unsigned int buffer {};
    unsigned int texture {};

    unsigned int seed {};

    int width {};
    int height {};

    public:
        void initialise(int width, int height, unsigned int seed) {
            this->width = width;
            this->height = height;
            this->seed = seed;
            initialiseStatic();
            initialiseInstance();
        }

        void update(Application*, int diameter, glm::ivec2 centre);
        void bind(GLenum);
};

#endif