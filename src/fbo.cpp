
#include <glad/glad.h>

#include "mesh.h"
#include "renderer.h"
#include "object.h"
#include "shader.h"
#include "fbo.h"
#include "app.h"

#include <iostream>

void FBO::bindForWriting() {
    glViewport(0, 0, width, height);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer);
}

void FBO::bindForReadingColor(GLenum texcoord) {
    glActiveTexture(texcoord);
    glBindTexture(GL_TEXTURE_2D, color_texture);
}

void FBO::bindForReadingDepth(GLenum texcoord) {
    glActiveTexture(texcoord);
    glBindTexture(GL_TEXTURE_2D, depth_texture);
}


void FBO::initialise() {
    glGenFramebuffers(1, &buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer);

    glGenTextures(1, &color_texture);
    glBindTexture(GL_TEXTURE_2D, color_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color_texture, 0);

    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
