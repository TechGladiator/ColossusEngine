#pragma once

#include "Core/Base.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <vector>

namespace Colossus
{
    struct MeshVertex
    {
        glm::vec3 Position {0.0f};
        glm::vec3 Normal {0.0f, 1.0f, 0.0f};
        glm::vec2 TexCoord {0.0f};
    };

    class Mesh
    {
    public:
        Mesh(const std::vector<MeshVertex>& vertices, const std::vector<uint32_t>& indices);
        ~Mesh();

        void Bind() const;
        void Draw() const;
        uint32_t GetIndexCount() const { return m_IndexCount; }

        static Ref<Mesh> CreateCube();

    private:
        uint32_t m_VertexArray = 0;
        uint32_t m_VertexBuffer = 0;
        uint32_t m_IndexBuffer = 0;
        uint32_t m_IndexCount = 0;
    };
}
