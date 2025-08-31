#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include <variant>
#include <string>
#include <utility>

#include <glm/glm.hpp>

#include "component.h"
#include "shader.h"

class Application;
class Mesh;

template<typename T>
using vec = std::vector<T>;

template<typename S, typename T>
using pair = std::pair<S, T>;

using string = std::string;
using uniform = std::variant<float, int, unsigned int, glm::ivec2>;

class Renderer : public Component {

    private:
        Mesh* mesh { nullptr };
        ShaderID shader {};
        glm::vec3 color {};

        vec<pair<string, uniform>> uniforms {};

    public:
        Renderer(Mesh* mesh, ShaderID shader, glm::vec3 color) : mesh { mesh }, shader { shader }, color { color } {}

        void render(Application*) override;

        void storeUniform(std::string, uniform);
};

#endif