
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
    // Frame buffer
    glGenFramebuffers(1, &buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer);

    // Depth texture
    if (depth) {
        glGenTextures(1, &depth_texture);
        glBindTexture(GL_TEXTURE_2D, depth_texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        
        glBindTexture(GL_TEXTURE_2D, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth_texture, 0);
    }
    // No depth *texture*, but this is still used for 3D, so we need a depth attachment
    else if (!two_dimensional) {
        glGenRenderbuffers(1, &depth_texture);
        glBindRenderbuffer(GL_RENDERBUFFER, depth_texture);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth_texture);
    }

    // Color texture
    if (color) {
        glGenTextures(1, &color_texture);
        glBindTexture(GL_TEXTURE_2D, color_texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, 0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
        glBindTexture(GL_TEXTURE_2D, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color_texture, 0);
    }
    // No color texture
    else {
        GLenum draw_buffers[1] { GL_NONE };
        glDrawBuffers(1, draw_buffers);
        glReadBuffer(GL_NONE);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
