#ifndef SHADER_H
#define SHADER_H

#include <string>

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

class Shader {
    private:
        unsigned int program {};

    public:
        void initialise(std::string vert, std::string frag);

        void use();

        void setUniform(std::string, glm::mat4);

        void setUniform(std::string, int);

        void setUniform(std::string, float);

        void setUniform(std::string, glm::vec3);
};

#endif