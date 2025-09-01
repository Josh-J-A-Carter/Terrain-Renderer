#ifndef SHADER_H
#define SHADER_H

#include <string>

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

enum ShaderID {
    DEFAULT,
    TERRAIN,
    RNG,
    POSTPROCESSING
};

class Shader {
    private:
        unsigned int program {};
        ShaderID identifier {};

    public:
        Shader(ShaderID identifier) : identifier { identifier } {}

        void initialise(std::string vert, std::string frag);

        void use();

        ShaderID getIdentifier() { return identifier; }

        void setUniform(std::string, glm::mat4);
        void setUniform(std::string, int);
        void setUniform(std::string, unsigned int);
        void setUniform(std::string, float);
        void setUniform(std::string, glm::vec3);
        void setUniform(std::string, glm::ivec2);
};

#endif
