#pragma once

#include <glad/gl.h>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

inline std::string readTextFile(const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Cannot open file: " + path);
    }
    std::ostringstream result;
    result << input.rdbuf();
    return result.str();
}

inline GLuint compileShader(GLenum type, const std::string& source) {
    const GLuint shader = glCreateShader(type);
    const char* text = source.c_str();
    glShaderSource(shader, 1, &text, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == GL_TRUE) {
        return shader;
    }

    GLint length = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    std::string log(static_cast<std::size_t>(std::max(length, 1)), '\0');
    glGetShaderInfoLog(shader, static_cast<GLsizei>(log.size()), nullptr, log.data());
    glDeleteShader(shader);
    throw std::runtime_error("Shader compilation failed: " + log);
}

inline GLuint makeProgram(const std::string& vertexPath,
                          const std::string& fragmentPath) {
    const std::string vertexText = readTextFile(vertexPath);
    const std::string fragmentText = readTextFile(fragmentPath);
    const GLuint vertex = compileShader(GL_VERTEX_SHADER, vertexText);
    GLuint fragment = 0;
    GLuint program = 0;

    try {
        fragment = compileShader(GL_FRAGMENT_SHADER, fragmentText);
        program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glLinkProgram(program);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (success != GL_TRUE) {
            GLint length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
            std::string log(static_cast<std::size_t>(std::max(length, 1)), '\0');
            glGetProgramInfoLog(program, static_cast<GLsizei>(log.size()), nullptr, log.data());
            throw std::runtime_error("Program linking failed: " + log);
        }
    } catch (...) {
        if (program != 0) glDeleteProgram(program);
        if (fragment != 0) glDeleteShader(fragment);
        glDeleteShader(vertex);
        throw;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}

inline GLint requiredUniform(GLuint program, const char* name) {
    const GLint location = glGetUniformLocation(program, name);
    if (location < 0) {
        throw std::runtime_error(std::string("Uniform missing or inactive: ") + name);
    }
    return location;
}