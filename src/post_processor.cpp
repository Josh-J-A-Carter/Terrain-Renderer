
#include <glad/glad.h>

#include "mesh.h"
#include "renderer.h"
#include "object.h"
#include "shader.h"
#include "fbo.h"
#include "app.h"
#include "post_processor.h"

#include <iostream>

Mesh* PostProcessor::quadMesh;
bool PostProcessor::initialised;

void PostProcessor::render(Application* app) {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, app->width(), app->height());
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    fbo.bindForReadingColor(GL_TEXTURE0);
    fbo.bindForReadingDepth(GL_TEXTURE1);

    storeUniform("color_data", 0);
    storeUniform("depth_data", 1);
    
    Renderer::render(app);
}

Mesh* PostProcessor::generateMesh() {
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

void PostProcessor::bindForWriting() {
    fbo.bindForWriting();
}
