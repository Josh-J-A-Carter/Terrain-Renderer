#ifndef SHADER_H
#define SHADER_H

#include <string>

class Shader {
    private:
        unsigned int program {};

        void initialise(std::string vert, std::string frag);

    public:
        Shader(std::string vert_filename, std::string frag_filename) {
            initialise(vert_filename, frag_filename);
        }

        void use();
};

#endif