#include "renderer/Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

namespace phenolab {

Shader::Shader() : programID_(0) {}

Shader::~Shader() {
    cleanup();
}

Shader::Shader(Shader&& other) noexcept
    : programID_(other.programID_)
    , errorLog_(std::move(other.errorLog_))
{
    other.programID_ = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        cleanup();
        programID_ = other.programID_;
        errorLog_ = std::move(other.errorLog_);
        other.programID_ = 0;
    }
    return *this;
}

bool Shader::loadFromSource(const std::string& vertexSource, const std::string& fragmentSource) {
    cleanup();
    errorLog_.clear();

    // Compile vertex shader
    GLuint vertexShaderID = 0;
    if (!compileShader(vertexSource, GL_VERTEX_SHADER, vertexShaderID)) {
        return false;
    }

    // Compile fragment shader
    GLuint fragmentShaderID = 0;
    if (!compileShader(fragmentSource, GL_FRAGMENT_SHADER, fragmentShaderID)) {
        glDeleteShader(vertexShaderID);
        return false;
    }

    // Link program
    if (!linkProgram(vertexShaderID, fragmentShaderID)) {
        glDeleteShader(vertexShaderID);
        glDeleteShader(fragmentShaderID);
        return false;
    }

    // Clean up shader objects (no longer needed after linking)
    glDeleteShader(vertexShaderID);
    glDeleteShader(fragmentShaderID);

    return true;
}

bool Shader::loadFromFile(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertexSource, fragmentSource;

    if (!readFile(vertexPath, vertexSource)) {
        errorLog_ = "Failed to read vertex shader file: " + vertexPath;
        return false;
    }

    if (!readFile(fragmentPath, fragmentSource)) {
        errorLog_ = "Failed to read fragment shader file: " + fragmentPath;
        return false;
    }

    return loadFromSource(vertexSource, fragmentSource);
}

void Shader::use() const {
    if (programID_ != 0) {
        glUseProgram(programID_);
    }
}

void Shader::unuse() const {
    glUseProgram(0);
}

void Shader::setInt(const std::string& name, int value) const {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform1i(location, value);
    }
}

void Shader::setFloat(const std::string& name, float value) const {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform1f(location, value);
    }
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform3f(location, value.x, value.y, value.z);
    }
}

void Shader::setVec3(const std::string& name, float x, float y, float z) const {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform3f(location, x, y, z);
    }
}

void Shader::setMat3(const std::string& name, const glm::mat3& value) const {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniformMatrix3fv(location, 1, GL_FALSE, &value[0][0]);
    }
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniformMatrix4fv(location, 1, GL_FALSE, &value[0][0]);
    }
}

bool Shader::compileShader(const std::string& source, GLenum type, GLuint& outShaderID) {
    outShaderID = glCreateShader(type);
    
    const char* sourcePtr = source.c_str();
    glShaderSource(outShaderID, 1, &sourcePtr, nullptr);
    glCompileShader(outShaderID);

    // Check compilation status
    GLint success = 0;
    glGetShaderiv(outShaderID, GL_COMPILE_STATUS, &success);

    if (!success) {
        GLint logLength = 0;
        glGetShaderiv(outShaderID, GL_INFO_LOG_LENGTH, &logLength);
        
        std::vector<char> infoLog(logLength);
        glGetShaderInfoLog(outShaderID, logLength, nullptr, infoLog.data());

        const char* shaderType = (type == GL_VERTEX_SHADER) ? "vertex" : "fragment";
        errorLog_ = std::string("Shader compilation failed (") + shaderType + "):\n" + infoLog.data();
        
        glDeleteShader(outShaderID);
        outShaderID = 0;
        return false;
    }

    return true;
}

bool Shader::linkProgram(GLuint vertexShaderID, GLuint fragmentShaderID) {
    programID_ = glCreateProgram();
    
    glAttachShader(programID_, vertexShaderID);
    glAttachShader(programID_, fragmentShaderID);
    glLinkProgram(programID_);

    // Check linking status
    GLint success = 0;
    glGetProgramiv(programID_, GL_LINK_STATUS, &success);

    if (!success) {
        GLint logLength = 0;
        glGetProgramiv(programID_, GL_INFO_LOG_LENGTH, &logLength);
        
        std::vector<char> infoLog(logLength);
        glGetProgramInfoLog(programID_, logLength, nullptr, infoLog.data());

        errorLog_ = std::string("Shader linking failed:\n") + infoLog.data();
        
        glDeleteProgram(programID_);
        programID_ = 0;
        return false;
    }

    return true;
}

bool Shader::readFile(const std::string& filePath, std::string& outContent) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    outContent = buffer.str();
    
    return true;
}

GLint Shader::getUniformLocation(const std::string& name) const {
    if (programID_ == 0) {
        std::cerr << "Shader::getUniformLocation() - Shader program not loaded\n";
        return -1;
    }

    GLint location = glGetUniformLocation(programID_, name.c_str());
    if (location == -1) {
        std::cerr << "Shader::getUniformLocation() - Uniform '" << name << "' not found\n";
    }
    
    return location;
}

void Shader::cleanup() {
    if (programID_ != 0) {
        glDeleteProgram(programID_);
        programID_ = 0;
    }
}

} // namespace phenolab
