#include "Shader.h"
#include <glad/glad.h>
#include "Core/Log.h"
#include <glm/gtc/type_ptr.hpp>

namespace Engine {

    Shader::Shader(const std::string& vertexSource, const std::string& fragmentSource) {
        // Vertex Shader
        uint32_t vertexShader = glCreateShader(GL_VERTEX_SHADER);
        const char* source = vertexSource.c_str();
        glShaderSource(vertexShader, 1, &source, 0);
        glCompileShader(vertexShader);

        // Check errors
        int success;
        char infoLog[512];
        glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
            ENGINE_CORE_ERROR("Vertex Shader Compilation Failed:\n{0}", infoLog);
        }

        // Fragment Shader
        uint32_t fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        source = fragmentSource.c_str();
        glShaderSource(fragmentShader, 1, &source, 0);
        glCompileShader(fragmentShader);

        glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
            ENGINE_CORE_ERROR("Fragment Shader Compilation Failed:\n{0}", infoLog);
        }

        // Shader Program
        m_RendererID = glCreateProgram();
        glAttachShader(m_RendererID, vertexShader);
        glAttachShader(m_RendererID, fragmentShader);
        glLinkProgram(m_RendererID);

        glGetProgramiv(m_RendererID, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(m_RendererID, 512, NULL, infoLog);
            ENGINE_CORE_ERROR("Shader Program Linking Failed:\n{0}", infoLog);
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    Shader::~Shader() {
        glDeleteProgram(m_RendererID);
    }

    void Shader::Bind() const {
        glUseProgram(m_RendererID);
    }

    void Shader::Unbind() const {
        glUseProgram(0);
    }

    void Shader::SetInt(const std::string& name, int value) {
        glUniform1i(glGetUniformLocation(m_RendererID, name.c_str()), value);
    }

    void Shader::SetMat4(const std::string& name, const glm::mat4& value) {
        glUniformMatrix4fv(glGetUniformLocation(m_RendererID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
    }

    void Shader::SetFloat3(const std::string& name, const glm::vec3& value) {
        glUniform3f(glGetUniformLocation(m_RendererID, name.c_str()), value.x, value.y, value.z);
    }

    void Shader::SetFloat4(const std::string& name, const glm::vec4& value) {
        glUniform4f(glGetUniformLocation(m_RendererID, name.c_str()), value.x, value.y, value.z, value.w);
    }

}
