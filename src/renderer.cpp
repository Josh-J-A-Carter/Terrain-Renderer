#include <glad/glad.h>

#include <iostream>

#include "app.h"
#include "renderer.h"
#include "mesh.h"
#include "shader.h"

void Renderer::render(Application* app) {
    app->setActiveShader(shader);

    Shader* shader { app->getActiveShader() };

    for (int index = 0 ; index < uniforms.size() ; index += 1) {
        string key = uniforms[index].first;
        uniform val = uniforms[index].second;
        if (std::holds_alternative<float>(val)) shader->setUniform(key, std::get<float>(val));
        else if (std::holds_alternative<int>(val)) shader->setUniform(key, std::get<int>(val));
        else if (std::holds_alternative<unsigned int>(val)) shader->setUniform(key, std::get<unsigned int>(val));
        else if (std::holds_alternative<glm::ivec2>(val)) shader->setUniform(key, std::get<glm::ivec2>(val));
        else std::cerr << "Uniform variant error: Renderer::render has not handled this type." << std::endl;
    }
    
    shader->setUniform("mat_modl", transform->getModelMatrix());

    mesh->draw(app);
}

void Renderer::storeUniform(std::string key, uniform u) {
    for (int index = 0 ; index < uniforms.size() ; index += 1) {
        if (uniforms[index].first == key) {
            uniforms[index].second = u;
            return;
        }
    }

    uniforms.push_back({ key, u });
}