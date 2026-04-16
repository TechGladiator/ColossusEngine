#include "Engine/Renderer/Mesh.h"

#include <cmath>
#include <limits>
#include <utility>

#include <glad/glad.h>
#include <glm/common.hpp>

namespace Colossus
{
    Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices)
        : m_IndexCount(static_cast<uint32_t>(indices.size()))
    {
        if (!vertices.empty())
        {
            const float maxFloat = std::numeric_limits<float>::max();
            const float minFloat = std::numeric_limits<float>::lowest();
            m_BoundsMin = { maxFloat, maxFloat, maxFloat };
            m_BoundsMax = { minFloat, minFloat, minFloat };

            for (const Vertex& vertex : vertices)
            {
                const glm::vec3 position(vertex.Position[0], vertex.Position[1], vertex.Position[2]);
                m_BoundsMin = glm::min(m_BoundsMin, position);
                m_BoundsMax = glm::max(m_BoundsMax, position);
            }
        }

        glCreateVertexArrays(1, &m_VertexArray);
        glCreateBuffers(1, &m_VertexBuffer);
        glCreateBuffers(1, &m_IndexBuffer);

        glNamedBufferData(m_VertexBuffer, static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)), vertices.data(), GL_STATIC_DRAW);
        glNamedBufferData(m_IndexBuffer, static_cast<GLsizeiptr>(indices.size() * sizeof(uint32_t)), indices.data(), GL_STATIC_DRAW);

        glVertexArrayVertexBuffer(m_VertexArray, 0, m_VertexBuffer, 0, sizeof(Vertex));
        glVertexArrayElementBuffer(m_VertexArray, m_IndexBuffer);

        glEnableVertexArrayAttrib(m_VertexArray, 0);
        glVertexArrayAttribFormat(m_VertexArray, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, Position));
        glVertexArrayAttribBinding(m_VertexArray, 0, 0);

        glEnableVertexArrayAttrib(m_VertexArray, 1);
        glVertexArrayAttribFormat(m_VertexArray, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, Normal));
        glVertexArrayAttribBinding(m_VertexArray, 1, 0);

        glEnableVertexArrayAttrib(m_VertexArray, 2);
        glVertexArrayAttribFormat(m_VertexArray, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, TexCoord));
        glVertexArrayAttribBinding(m_VertexArray, 2, 0);
    }

    Mesh::Mesh(Mesh&& other) noexcept
        : m_VertexArray(std::exchange(other.m_VertexArray, 0)),
          m_VertexBuffer(std::exchange(other.m_VertexBuffer, 0)),
          m_IndexBuffer(std::exchange(other.m_IndexBuffer, 0)),
          m_IndexCount(std::exchange(other.m_IndexCount, 0)),
          m_BoundsMin(other.m_BoundsMin),
          m_BoundsMax(other.m_BoundsMax)
    {
    }

    Mesh& Mesh::operator=(Mesh&& other) noexcept
    {
        if (this != &other)
        {
            glDeleteBuffers(1, &m_IndexBuffer);
            glDeleteBuffers(1, &m_VertexBuffer);
            glDeleteVertexArrays(1, &m_VertexArray);

            m_VertexArray = std::exchange(other.m_VertexArray, 0);
            m_VertexBuffer = std::exchange(other.m_VertexBuffer, 0);
            m_IndexBuffer = std::exchange(other.m_IndexBuffer, 0);
            m_IndexCount = std::exchange(other.m_IndexCount, 0);
            m_BoundsMin = other.m_BoundsMin;
            m_BoundsMax = other.m_BoundsMax;
        }

        return *this;
    }

    Mesh::~Mesh()
    {
        glDeleteBuffers(1, &m_IndexBuffer);
        glDeleteBuffers(1, &m_VertexBuffer);
        glDeleteVertexArrays(1, &m_VertexArray);
    }

    void Mesh::Draw() const
    {
        glBindVertexArray(m_VertexArray);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_IndexCount), GL_UNSIGNED_INT, nullptr);
    }

    Mesh Mesh::CreateCube()
    {
        const std::vector<Vertex> vertices = {
            { { -0.5f, -0.5f, 0.5f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f } },
            { { 0.5f, -0.5f, 0.5f }, { 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f } },
            { { 0.5f, 0.5f, 0.5f }, { 0.0f, 0.0f, 1.0f }, { 1.0f, 1.0f } },
            { { -0.5f, 0.5f, 0.5f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f } },
            { { -0.5f, -0.5f, -0.5f }, { 0.0f, 0.0f, -1.0f }, { 1.0f, 0.0f } },
            { { 0.5f, -0.5f, -0.5f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f } },
            { { 0.5f, 0.5f, -0.5f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 1.0f } },
            { { -0.5f, 0.5f, -0.5f }, { 0.0f, 0.0f, -1.0f }, { 1.0f, 1.0f } },
            { { -0.5f, -0.5f, -0.5f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f } },
            { { -0.5f, -0.5f, 0.5f }, { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f } },
            { { -0.5f, 0.5f, 0.5f }, { -1.0f, 0.0f, 0.0f }, { 1.0f, 1.0f } },
            { { -0.5f, 0.5f, -0.5f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f } },
            { { 0.5f, -0.5f, -0.5f }, { 1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f } },
            { { 0.5f, -0.5f, 0.5f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f } },
            { { 0.5f, 0.5f, 0.5f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f } },
            { { 0.5f, 0.5f, -0.5f }, { 1.0f, 0.0f, 0.0f }, { 1.0f, 1.0f } },
            { { -0.5f, 0.5f, 0.5f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f } },
            { { 0.5f, 0.5f, 0.5f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f } },
            { { 0.5f, 0.5f, -0.5f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 1.0f } },
            { { -0.5f, 0.5f, -0.5f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f } },
            { { -0.5f, -0.5f, 0.5f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 1.0f } },
            { { 0.5f, -0.5f, 0.5f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 1.0f } },
            { { 0.5f, -0.5f, -0.5f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f } },
            { { -0.5f, -0.5f, -0.5f }, { 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f } }
        };

        const std::vector<uint32_t> indices = {
            0, 1, 2, 2, 3, 0,
            4, 5, 6, 6, 7, 4,
            8, 9, 10, 10, 11, 8,
            12, 13, 14, 14, 15, 12,
            16, 17, 18, 18, 19, 16,
            20, 21, 22, 22, 23, 20
        };

        return Mesh(vertices, indices);
    }

    Mesh Mesh::CreatePlane()
    {
        const std::vector<Vertex> vertices = {
            { { -0.5f, 0.0f, -0.5f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f } },
            { { 0.5f, 0.0f, -0.5f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f } },
            { { 0.5f, 0.0f, 0.5f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 1.0f } },
            { { -0.5f, 0.0f, 0.5f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f } }
        };

        const std::vector<uint32_t> indices = { 0, 1, 2, 2, 3, 0 };
        return Mesh(vertices, indices);
    }

    Mesh Mesh::CreateSphere(uint32_t latitudeSegments, uint32_t longitudeSegments)
    {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        vertices.reserve((latitudeSegments + 1) * (longitudeSegments + 1));
        indices.reserve(latitudeSegments * longitudeSegments * 6);

        constexpr float pi = 3.14159265359f;

        for (uint32_t lat = 0; lat <= latitudeSegments; ++lat)
        {
            const float v = static_cast<float>(lat) / static_cast<float>(latitudeSegments);
            const float theta = v * pi;
            const float sinTheta = std::sin(theta);
            const float cosTheta = std::cos(theta);

            for (uint32_t lon = 0; lon <= longitudeSegments; ++lon)
            {
                const float u = static_cast<float>(lon) / static_cast<float>(longitudeSegments);
                const float phi = u * pi * 2.0f;
                const float sinPhi = std::sin(phi);
                const float cosPhi = std::cos(phi);

                const float x = cosPhi * sinTheta;
                const float y = cosTheta;
                const float z = sinPhi * sinTheta;

                vertices.push_back({
                    { x * 0.5f, y * 0.5f, z * 0.5f },
                    { x, y, z },
                    { u, 1.0f - v }
                });
            }
        }

        const uint32_t stride = longitudeSegments + 1;
        for (uint32_t lat = 0; lat < latitudeSegments; ++lat)
        {
            for (uint32_t lon = 0; lon < longitudeSegments; ++lon)
            {
                const uint32_t first = lat * stride + lon;
                const uint32_t second = first + stride;

                indices.push_back(first);
                indices.push_back(second);
                indices.push_back(first + 1);

                indices.push_back(first + 1);
                indices.push_back(second);
                indices.push_back(second + 1);
            }
        }

        return Mesh(vertices, indices);
    }
}
