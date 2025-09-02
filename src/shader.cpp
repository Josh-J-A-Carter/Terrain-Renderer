#include <SDL2/SDL.h>

#include <glad/glad.h>

#include <glm/mat4x4.hpp>

#include "shader.h"
#include "utilities.h"

#include <iostream>

void Shader::use() {
    glUseProgram(program);
}

void Shader::initialise(std::string vert, std::string frag) {
    int success {};
    char info[512];

    // Vertex shader
    std::string vert_shader_src = readFile(vert);
    const char* vert_shader_src_arr { vert_shader_src.c_str() };
    
    unsigned int vert_shader;
    vert_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vert_shader, 1, &vert_shader_src_arr, NULL);
    glCompileShader(vert_shader);

    glGetShaderiv(vert_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512];
        glGetShaderInfoLog(vert_shader, 512, NULL, info);
        printf("Failed to compile vert shader '%s'; %s\n", vert.c_str(), info);
        std::cout << "src: " << vert_shader_src << std::endl;
        exit(EXIT_FAILURE);
    }

    // Fragment shader
    std::string frag_shader_src = readFile(frag);
    const char* frag_shader_src_arr { frag_shader_src.c_str() };

    unsigned int frag_shader;
    frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(frag_shader, 1, &frag_shader_src_arr, NULL);
    glCompileShader(frag_shader);
    glGetShaderiv(frag_shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512];
        glGetShaderInfoLog(frag_shader, 512, NULL, info);
        printf("Failed to compile frag shader '%s'; %s\n", frag.c_str(), info);
        exit(EXIT_FAILURE);
    }
    
    program = glCreateProgram();
    glAttachShader(program, vert_shader);
    glAttachShader(program, frag_shader);
    glLinkProgram(program);
    glDeleteShader(vert_shader);
    glDeleteShader(frag_shader);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char info[512];
        glGetProgramInfoLog(program, 512, NULL, info);
        printf("Failed to link shaders '%s', '%s'; %s\n", vert.c_str(), frag.c_str(), info);
        exit(EXIT_FAILURE);
    }
}

void Shader::setUniform(std::string name, glm::mat4 mat) {
    unsigned int loc = glGetUniformLocation(program, name.c_str());
    glUniformMatrix4fv(loc, 1, GL_FALSE, &mat[0][0]);
}


void Shader::setUniform(std::string name, int val) {
    unsigned int loc = glGetUniformLocation(program, name.c_str());
    glUniform1i(loc, val);
}

void Shader::setUniform(std::string name, unsigned int val) {
    unsigned int loc = glGetUniformLocation(program, name.c_str());
    glUniform1ui(loc, val);
}

void Shader::setUniform(std::string name, float val) {
    unsigned int loc = glGetUniformLocation(program, name.c_str());
    glUniform1f(loc, val);
}

void Shader::setUniform(std::string name, glm::vec3 vec) {
    unsigned int loc = glGetUniformLocation(program, name.c_str());
    glUniform3fv(loc, 1, &vec[0]);
}

void Shader::setUniform(std::string name, glm::ivec2 vec) {
    unsigned int loc = glGetUniformLocation(program, name.c_str());
    glUniform2iv(loc, 1, &vec[0]);
}

