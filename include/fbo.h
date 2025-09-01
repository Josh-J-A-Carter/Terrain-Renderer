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

    bool color {};
    bool depth {};
    bool two_dimensional {};

    public:
        void initialise(int width, int height, bool color, bool depth, bool two_dimensional) {
            this->width = width;
            this->height = height;

            this->color = color;
            this->depth = depth;
            this->two_dimensional = two_dimensional;

            initialise();
        }

        void bindForWriting();
        void bindForReadingColor(GLenum);
        void bindForReadingDepth(GLenum);
};

#endif