#ifndef PHENOLAB_SHADER_H
#define PHENOLAB_SHADER_H

#include <string>
#include <glm/glm.hpp>

#ifdef __APPLE__
#include <OpenGL/gl3.h>
#else
#include <GL/gl.h>
#endif

namespace phenolab {

/**
 * @brief Shader program wrapper for loading, compiling, and managing OpenGL shaders
 * 
 * This class handles vertex and fragment shader compilation, linking, and uniform management.
 * It provides a clean interface for shader operations with detailed error reporting.
 */
class Shader {
public:
    /**
     * @brief Default constructor - creates invalid shader
     */
    Shader();

    /**
     * @brief Destructor - cleans up shader program
     */
    ~Shader();

    // Non-copyable
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    // Movable
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    /**
     * @brief Load and compile shader from source code strings
     * @param vertexSource Vertex shader GLSL source code
     * @param fragmentSource Fragment shader GLSL source code
     * @return true if compilation and linking successful, false otherwise
     */
    bool loadFromSource(const std::string& vertexSource, const std::string& fragmentSource);

    /**
     * @brief Load and compile shader from files
     * @param vertexPath Path to vertex shader file
     * @param fragmentPath Path to fragment shader file
     * @return true if loading, compilation and linking successful, false otherwise
     */
    bool loadFromFile(const std::string& vertexPath, const std::string& fragmentPath);

    /**
     * @brief Activate this shader program for rendering
     */
    void use() const;

    /**
     * @brief Deactivate shader program
     */
    void unuse() const;

    /**
     * @brief Check if shader program is valid and ready to use
     */
    bool isValid() const { return programID_ != 0; }

    /**
     * @brief Get OpenGL program ID
     */
    GLuint getProgramID() const { return programID_; }

    /**
     * @brief Get last compilation/linking error message
     */
    const std::string& getErrorLog() const { return errorLog_; }

    // --- Uniform setters ---

    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setVec3(const std::string& name, float x, float y, float z) const;
    void setMat3(const std::string& name, const glm::mat3& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;

private:
    GLuint programID_;      ///< OpenGL shader program ID
    std::string errorLog_;  ///< Last error message

    /**
     * @brief Compile a shader from source
     * @param source Shader source code
     * @param type GL_VERTEX_SHADER or GL_FRAGMENT_SHADER
     * @param outShaderID Output shader ID if successful
     * @return true if compilation successful
     */
    bool compileShader(const std::string& source, GLenum type, GLuint& outShaderID);

    /**
     * @brief Link vertex and fragment shaders into program
     * @param vertexShaderID Compiled vertex shader ID
     * @param fragmentShaderID Compiled fragment shader ID
     * @return true if linking successful
     */
    bool linkProgram(GLuint vertexShaderID, GLuint fragmentShaderID);

    /**
     * @brief Read file content into string
     * @param filePath Path to file
     * @param outContent Output content string
     * @return true if file read successfully
     */
    bool readFile(const std::string& filePath, std::string& outContent);

    /**
     * @brief Get uniform location with caching and error checking
     */
    GLint getUniformLocation(const std::string& name) const;

    /**
     * @brief Clean up shader program
     */
    void cleanup();
};

} // namespace phenolab

#endif // PHENOLAB_SHADER_H
