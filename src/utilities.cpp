#include <iostream>
#include <fstream>
#include <string>

#include <glad/glad.h>

#include "utilities.h"

std::string readFile(std::string name) {
    std::string result {};

    std::string line {};

    std::ifstream file { name };

    // Make sure the file actually exists
    if (file.is_open() == false) {
        std::cerr << "Fatal: unable to find file \"" << name << "\"." << std::endl;
        exit(EXIT_FAILURE);
    }

    while (std::getline(file, line)) {
        result.append(line)
              .append("\n");
    }

    file.close();

    const std::string delimiter { "{CUT}" };
    int begin = result.find(delimiter) + delimiter.length();

    int end = result.find(delimiter, begin);

    return result.substr(begin, end - begin);
}

void gl_error() {
    unsigned int status = glGetError();
    if (status) {
        printf("OpenGL Error, with code %d\n", status);
    }
}
