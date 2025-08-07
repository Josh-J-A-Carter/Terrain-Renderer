#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>

#include "component.h"
#include "shader.h"

class Application;
class Mesh;

class Renderer : public Component {

    private:
        Mesh* mesh { nullptr };
        ShaderID shader {};
        glm::vec3 color {};

    public:
        Renderer(Mesh* mesh, ShaderID shader, glm::vec3 color) : mesh { mesh }, shader { shader }, color { color } {}

        void render(Application*) override;
};

#endif