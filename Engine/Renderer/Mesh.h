#pragma once

#include <cstdint>
#include <vector>

namespace Colossus
{
    // Interleaved vertex format consumed by the static mesh renderer.
    struct Vertex
    {
        float Position[3];
        float Normal[3];
        float TexCoord[2];
    };

    // OpenGL vertex/index buffer wrapper for drawable static geometry.
    class Mesh
    {
    public:
        Mesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;
        Mesh(Mesh&& other) noexcept;
        Mesh& operator=(Mesh&& other) noexcept;
        ~Mesh();

        void Draw() const;

        static Mesh CreateCube();
        static Mesh CreatePlane();
        static Mesh CreateSphere(uint32_t latitudeSegments = 16, uint32_t longitudeSegments = 24);

    private:
        unsigned int m_VertexArray = 0;
        unsigned int m_VertexBuffer = 0;
        unsigned int m_IndexBuffer = 0;
        uint32_t m_IndexCount = 0;
    };
}
