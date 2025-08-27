
#include <glad/glad.h>

#include "mesh.h"
#include "renderer.h"
#include "object.h"
#include "shader.h"
#include "fbo.h"
#include "app.h"

#include <iostream>

Mesh* FBO::quadMesh;
Object* FBO::quad;
bool FBO::initialised;

void FBO::update(Application* app, int diameter, glm::ivec2 centre) {
    glViewport(0, 0, width, height);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer);
    app->setActiveShader(ShaderID::RNG);
    app->getActiveShader()->setUniform("chunk_diameter", diameter);
    app->getActiveShader()->setUniform("chunk_centre", centre);

    app->getActiveShader()->setUniform("map_seed", seed);
    app->getActiveShader()->setUniform("base_freq", base_freq);
    app->getActiveShader()->setUniform("base_ampl", base_ampl);
    app->getActiveShader()->setUniform("base_noise", base_noise);
    quad->render(app);
    glViewport(0, 0, app->width(), app->height());
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FBO::bind(GLenum texcoord) {
    glActiveTexture(texcoord);
    glBindTexture(GL_TEXTURE_2D, texture);
}

void FBO::initialiseInstance() {
    glGenFramebuffers(1, &buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer);

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FBO::initialiseStatic() {
    if (initialised) return;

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

    quad = new Object({ new Renderer(quadMesh, ShaderID::RNG, {}) });
}

