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

    void initialise();

    unsigned int buffer {};
    unsigned int color_texture {};
    unsigned int depth_texture {};

    int width {};
    int height {};

    public:
        void initialise(int width, int height, unsigned int seed) {
            this->width = width;
            this->height = height;

            initialise();
        }

        void bindForWriting();
        void bindForReadingColor(GLenum);
        void bindForReadingDepth(GLenum);
};

#endif