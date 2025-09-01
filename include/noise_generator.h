#ifndef NOISE_GENERATOR_H
#define NOISE_GENERATOR_H

#include <glm/glm.hpp>

#include "object.h"
#include "component.h"
#include "renderer.h"
#include "fbo.h"

class Application;

class NoiseGenerator : public Renderer {
    private:
        static Mesh* quadMesh;
        static bool initialised;

        FBO fbo {};
    
        int width {};
        int height {};

        unsigned int seed {};

        float base_freq { 1.0f };
        float base_ampl { 1.0f };
        float base_noise { 0.0f };

        static Mesh* generateMesh();

    public:
        NoiseGenerator(int width, int height) : Renderer(generateMesh(), ShaderID::RNG, {}) {
            this->width = width;
            this->height = height;

            fbo.initialise(width, height, true, false, true);
        }

        NoiseGenerator(int width, int height, unsigned int seed, float base_freq, float base_ampl, float base_noise)
            : NoiseGenerator(width, height) {

            this->seed = seed;
            this->base_freq = base_freq;
            this->base_ampl = base_ampl;
            this->base_noise = base_noise;
            
            storeUniform("map_seed", seed);
            storeUniform("base_freq", base_freq);
            storeUniform("base_ampl", base_ampl);
            storeUniform("base_noise", base_noise);
        }

        void render(Application*) override;

        void bindForReading(GLenum);
};

#endif