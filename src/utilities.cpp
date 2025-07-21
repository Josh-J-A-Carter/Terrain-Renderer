#include <iostream>
#include <fstream>
#include <string>

#include <glad/glad.h>

#include "utilities.h"

std::string read_file(std::string name) {
    std::ifstream file { name };

    std::string text {};
    std::string line {};

    while (std::getline(file, line)) {
        text += line + "\n";
    }

    file.close();
    return text;
}

void gl_error() {
    unsigned int status = glGetError();
    if (status) {
        printf("OpenGL Error, with code %d\n", status);
    }
}
