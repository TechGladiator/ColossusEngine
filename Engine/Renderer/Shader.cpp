#include "Renderer/Shader.h"

#include "Core/Log.h"

#include <glad/glad.h>

#include <vector>

namespace Colossus
{
    Shader::Shader(std::string name, const std::string& vertexSource, const std::string& fragmentSource)
        : m_Name(std::move(name))
    {
        const uint32_t vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
        const uint32_t fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

        m_RendererID = glCreateProgram();
        glAttachShader(m_RendererID, vertexShader);
        glAttachShader(m_RendererID, fragmentShader);
        glLinkProgram(m_RendererID);

        int success = 0;
        glGetProgramiv(m_RendererID, GL_LINK_STATUS, &success);
        if (success == GL_FALSE)
        {
            int logLength = 0;
            glGetProgramiv(m_RendererID, GL_INFO_LOG_LENGTH, &logLength);
            std::vector<char> infoLog(static_cast<size_t>(logLength));
            glGetProgramInfoLog(m_RendererID, logLength, &logLength, infoLog.data());
            COLOSSUS_CORE_ERROR(infoLog.data());
            glDeleteProgram(m_RendererID);
            m_RendererID = 0;
        }

        glDetachShader(m_RendererID, vertexShader);
        glDetachShader(m_RendererID, fragmentShader);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    Shader::~Shader()
    {
        glDeleteProgram(m_RendererID);
    }

    void Shader::Bind() const
    {
        glUseProgram(m_RendererID);
    }

    void Shader::Unbind() const
    {
        glUseProgram(0);
    }

    void Shader::SetInt(const std::string& name, int value) const
    {
        glUniform1i(GetUniformLocation(name), value);
    }

    void Shader::SetFloat(const std::string& name, float value) const
    {
        glUniform1f(GetUniformLocation(name), value);
    }

    void Shader::SetVec3(const std::string& name, const glm::vec3& value) const
    {
        glUniform3f(GetUniformLocation(name), value.x, value.y, value.z);
    }

    void Shader::SetVec4(const std::string& name, const glm::vec4& value) const
    {
        glUniform4f(GetUniformLocation(name), value.x, value.y, value.z, value.w);
    }

    void Shader::SetMat4(const std::string& name, const glm::mat4& value) const
    {
        glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, &value[0][0]);
    }

    int Shader::GetUniformLocation(const std::string& name) const
    {
        return glGetUniformLocation(m_RendererID, name.c_str());
    }

    uint32_t Shader::CompileShader(uint32_t type, const std::string& source)
    {
        const uint32_t shader = glCreateShader(type);
        const char* sourcePointer = source.c_str();
        glShaderSource(shader, 1, &sourcePointer, nullptr);
        glCompileShader(shader);

        int success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (success == GL_FALSE)
        {
            int logLength = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
            std::vector<char> infoLog(static_cast<size_t>(logLength));
            glGetShaderInfoLog(shader, logLength, &logLength, infoLog.data());
            COLOSSUS_CORE_ERROR(infoLog.data());
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }
}
