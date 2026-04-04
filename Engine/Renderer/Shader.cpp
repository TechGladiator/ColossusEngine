#include "Engine/Renderer/Shader.h"

#include <array>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include <glad/glad.h>

namespace Colossus
{
    namespace
    {
        unsigned int ShaderTypeFromString(const std::string& type)
        {
            if (type == "vertex")
            {
                return GL_VERTEX_SHADER;
            }

            if (type == "fragment")
            {
                return GL_FRAGMENT_SHADER;
            }

            throw std::runtime_error("Unknown shader stage: " + type);
        }
    }

    Shader::Shader(const std::filesystem::path& path)
    {
        const std::string source = ReadFile(path);
        const auto sources = PreProcess(source);

        m_RendererId = glCreateProgram();
        std::array<unsigned int, 2> shaderIds {};
        std::size_t index = 0;

        for (const auto& [type, code] : sources)
        {
            const unsigned int shader = CompileShader(type, code);
            glAttachShader(m_RendererId, shader);
            shaderIds[index++] = shader;
        }

        glLinkProgram(m_RendererId);

        int linked = 0;
        glGetProgramiv(m_RendererId, GL_LINK_STATUS, &linked);
        if (linked == GL_FALSE)
        {
            int length = 0;
            glGetProgramiv(m_RendererId, GL_INFO_LOG_LENGTH, &length);
            std::string message(static_cast<std::size_t>(length), '\0');
            glGetProgramInfoLog(m_RendererId, length, &length, message.data());
            throw std::runtime_error("Failed to link shader: " + message);
        }

        for (const auto id : shaderIds)
        {
            if (id != 0)
            {
                glDetachShader(m_RendererId, id);
                glDeleteShader(id);
            }
        }
    }

    Shader::~Shader()
    {
        glDeleteProgram(m_RendererId);
    }

    void Shader::Bind() const
    {
        glUseProgram(m_RendererId);
    }

    void Shader::SetInt(const std::string& name, int value) const
    {
        glUniform1i(GetUniformLocation(name), value);
    }

    void Shader::SetFloat(const std::string& name, float value) const
    {
        glUniform1f(GetUniformLocation(name), value);
    }

    void Shader::SetFloat3(const std::string& name, const glm::vec3& value) const
    {
        glUniform3f(GetUniformLocation(name), value.x, value.y, value.z);
    }

    void Shader::SetFloat4(const std::string& name, const glm::vec4& value) const
    {
        glUniform4f(GetUniformLocation(name), value.x, value.y, value.z, value.w);
    }

    void Shader::SetMat4(const std::string& name, const glm::mat4& value) const
    {
        glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, &value[0][0]);
    }

    std::string Shader::ReadFile(const std::filesystem::path& path)
    {
        std::ifstream stream(path, std::ios::binary);
        if (!stream.is_open())
        {
            throw std::runtime_error("Failed to read shader file: " + path.string());
        }

        std::stringstream buffer;
        buffer << stream.rdbuf();
        return buffer.str();
    }

    std::unordered_map<unsigned int, std::string> Shader::PreProcess(const std::string& source)
    {
        std::unordered_map<unsigned int, std::string> shaderSources;
        constexpr std::string_view token = "#type";
        std::size_t position = source.find(token, 0);

        while (position != std::string::npos)
        {
            const std::size_t eol = source.find_first_of("\r\n", position);
            const std::size_t begin = position + token.size() + 1;
            const std::string type = source.substr(begin, eol - begin);
            const std::size_t nextLinePosition = source.find_first_not_of("\r\n", eol);
            position = source.find(token, nextLinePosition);
            shaderSources[ShaderTypeFromString(type)] = source.substr(nextLinePosition, position - nextLinePosition);
        }

        return shaderSources;
    }

    unsigned int Shader::CompileShader(unsigned int type, const std::string& source)
    {
        const unsigned int id = glCreateShader(type);
        const char* sourcePointer = source.c_str();
        glShaderSource(id, 1, &sourcePointer, nullptr);
        glCompileShader(id);

        int compiled = 0;
        glGetShaderiv(id, GL_COMPILE_STATUS, &compiled);
        if (compiled == GL_FALSE)
        {
            int length = 0;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
            std::string message(static_cast<std::size_t>(length), '\0');
            glGetShaderInfoLog(id, length, &length, message.data());
            throw std::runtime_error("Failed to compile shader: " + message);
        }

        return id;
    }

    int Shader::GetUniformLocation(const std::string& name) const
    {
        if (const auto iterator = m_UniformCache.find(name); iterator != m_UniformCache.end())
        {
            return iterator->second;
        }

        const int location = glGetUniformLocation(m_RendererId, name.c_str());
        m_UniformCache[name] = location;
        return location;
    }
}
