#ifndef POST_PROCESSOR_H
#define POST_PROCESSOR_H

#include <glm/glm.hpp>

#include "object.h"
#include "component.h"
#include "renderer.h"
#include "fbo.h"

class Application;

class PostProcessor : public Renderer {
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
        PostProcessor(int width, int height) : Renderer(generateMesh(), ShaderID::POSTPROCESSING, {}) {
            this->width = width;
            this->height = height;

            fbo.initialise(width, height, true, true, false);
        }

        void render(Application*) override;

        void bindForWriting();
};

#endif