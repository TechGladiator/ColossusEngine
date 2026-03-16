#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

#include <glm/glm.hpp>

namespace Colossus
{
    // OpenGL shader program wrapper with uniform caching utilities.
    class Shader
    {
    public:
        explicit Shader(const std::filesystem::path& path);
        ~Shader();

        void Bind() const;

        void SetInt(const std::string& name, int value) const;
        void SetFloat(const std::string& name, float value) const;
        void SetFloat3(const std::string& name, const glm::vec3& value) const;
        void SetFloat4(const std::string& name, const glm::vec4& value) const;
        void SetMat4(const std::string& name, const glm::mat4& value) const;

    private:
        static std::string ReadFile(const std::filesystem::path& path);
        static std::unordered_map<unsigned int, std::string> PreProcess(const std::string& source);
        static unsigned int CompileShader(unsigned int type, const std::string& source);

        int GetUniformLocation(const std::string& name) const;

        unsigned int m_RendererId = 0;
        mutable std::unordered_map<std::string, int> m_UniformCache;
    };
}
