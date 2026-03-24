#pragma once

#include <glm/glm.hpp>

#include <cstdint>
#include <string>

namespace Colossus
{
    class Shader
    {
    public:
        Shader(std::string name, const std::string& vertexSource, const std::string& fragmentSource);
        ~Shader();

        void Bind() const;
        void Unbind() const;

        void SetInt(const std::string& name, int value) const;
        void SetFloat(const std::string& name, float value) const;
        void SetVec3(const std::string& name, const glm::vec3& value) const;
        void SetVec4(const std::string& name, const glm::vec4& value) const;
        void SetMat4(const std::string& name, const glm::mat4& value) const;

        const std::string& GetName() const { return m_Name; }
        uint32_t GetRendererID() const { return m_RendererID; }

    private:
        int GetUniformLocation(const std::string& name) const;
        static uint32_t CompileShader(uint32_t type, const std::string& source);

    private:
        std::string m_Name;
        uint32_t m_RendererID = 0;
    };
}
