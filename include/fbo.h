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
    float base_freq { 1.0f };
    float base_ampl { 1.0f };
    float base_noise { 0.0f };

    int width {};
    int height {};

    public:
        void initialise(int width, int height, unsigned int seed,
                        float base_freq, float base_ampl, float base_noise) {
            this->width = width;
            this->height = height;

            this->seed = seed;
            this->base_freq = base_freq;
            this->base_ampl = base_ampl;
            this->base_noise = base_noise;

            initialiseStatic();
            initialiseInstance();
        }

        void initialise(int width, int height, unsigned int seed) {
            initialise(width, height, seed, base_freq, base_ampl, base_noise);
        }

        void update(Application*, int diameter, glm::ivec2 centre);
        void bind(GLenum);
};

#endif