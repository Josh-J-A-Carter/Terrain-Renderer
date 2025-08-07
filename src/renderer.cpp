#include <glad/glad.h>

#include "app.h"
#include "renderer.h"
#include "mesh.h"
#include "shader.h"

void Renderer::render(Application* app) {
    app->setActiveShader(shader);
    app->getActiveShader()->setUniform("mat_modl", transform->getModelMatrix());

    app->getActiveShader()->setUniform("terrain_color", color);

    mesh->draw(app);
}

