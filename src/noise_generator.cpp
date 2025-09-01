
#include <glad/glad.h>

#include "mesh.h"
#include "renderer.h"
#include "object.h"
#include "shader.h"
#include "fbo.h"
#include "app.h"
#include "noise_generator.h"

#include <iostream>

Mesh* NoiseGenerator::quadMesh;
bool NoiseGenerator::initialised;

void NoiseGenerator::render(Application* app) {
    fbo.bindForWriting();
    
    Renderer::render(app);

    glViewport(0, 0, app->width(), app->height());
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

Mesh* NoiseGenerator::generateMesh() {
    if (initialised) return quadMesh;

    initialised = true;


    // Quad for rendering height data to
    float vert[] = {
        1.0f,  1.0f, 0.0f, 1.0f, 1.0f,  // top right
        1.0f, -1.0f, 0.0f, 1.0f, 0.0f,  // bottom right
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, // bottom left
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,  // top left
    };

    unsigned int ind[] { 0, 1, 3,     1, 2, 3 };

    quadMesh = new Mesh(
        vert, 4,
        ind, 6,
        // 3d pos + uv
        { 3, 2 }
    );

    return quadMesh;
}

void NoiseGenerator::bindForReading(GLenum texcoord) {
    fbo.bindForReadingColor(texcoord);
}
