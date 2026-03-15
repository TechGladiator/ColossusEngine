#include "Engine/Assets/MeshImporter.h"

#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>

#include <glm/geometric.hpp>
#include <glm/glm.hpp>

#include "Engine/Core/Log.h"
#include "Engine/Renderer/Mesh.h"

namespace Colossus
{
    namespace
    {
        struct OBJIndex
        {
            int Position = -1;
            int TexCoord = -1;
            int Normal = -1;

            bool operator==(const OBJIndex&) const = default;
        };

        struct OBJIndexHash
        {
            size_t operator()(const OBJIndex& index) const noexcept
            {
                size_t hash = std::hash<int>()(index.Position);
                hash ^= std::hash<int>()(index.TexCoord) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
                hash ^= std::hash<int>()(index.Normal) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
                return hash;
            }
        };

        OBJIndex ParseFaceVertex(const std::string& token)
        {
            OBJIndex index;
            std::stringstream stream(token);
            std::string segment;

            if (std::getline(stream, segment, '/') && !segment.empty())
            {
                index.Position = std::stoi(segment) - 1;
            }
            if (std::getline(stream, segment, '/') && !segment.empty())
            {
                index.TexCoord = std::stoi(segment) - 1;
            }
            if (std::getline(stream, segment, '/') && !segment.empty())
            {
                index.Normal = std::stoi(segment) - 1;
            }

            return index;
        }
    }

    Ref<Mesh> MeshImporter::ImportOBJ(const std::filesystem::path& path)
    {
        std::ifstream stream(path);
        if (!stream.is_open())
        {
            COLOSSUS_ERROR("Failed to open OBJ mesh: " + path.string());
            return nullptr;
        }

        std::vector<glm::vec3> positions;
        std::vector<glm::vec2> texCoords;
        std::vector<glm::vec3> normals;
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;
        std::unordered_map<OBJIndex, uint32_t, OBJIndexHash> vertexLookup;

        std::string line;
        while (std::getline(stream, line))
        {
            std::stringstream lineStream(line);
            std::string type;
            lineStream >> type;

            if (type == "v")
            {
                glm::vec3 position {};
                lineStream >> position.x >> position.y >> position.z;
                positions.push_back(position);
            }
            else if (type == "vt")
            {
                glm::vec2 texCoord {};
                lineStream >> texCoord.x >> texCoord.y;
                texCoords.push_back(texCoord);
            }
            else if (type == "vn")
            {
                glm::vec3 normal {};
                lineStream >> normal.x >> normal.y >> normal.z;
                normals.push_back(glm::normalize(normal));
            }
            else if (type == "f")
            {
                std::vector<OBJIndex> faceVertices;
                std::string token;
                while (lineStream >> token)
                {
                    faceVertices.push_back(ParseFaceVertex(token));
                }

                for (size_t triangleIndex = 1; triangleIndex + 1 < faceVertices.size(); ++triangleIndex)
                {
                    const OBJIndex triangle[3] = { faceVertices[0], faceVertices[triangleIndex], faceVertices[triangleIndex + 1] };

                    glm::vec3 fallbackNormal(0.0f, 1.0f, 0.0f);
                    if (triangle[0].Position >= 0 && triangle[1].Position >= 0 && triangle[2].Position >= 0)
                    {
                        const glm::vec3 edgeA = positions[triangle[1].Position] - positions[triangle[0].Position];
                        const glm::vec3 edgeB = positions[triangle[2].Position] - positions[triangle[0].Position];
                        if (glm::length(edgeA) > 0.0f && glm::length(edgeB) > 0.0f)
                        {
                            fallbackNormal = glm::normalize(glm::cross(edgeA, edgeB));
                        }
                    }

                    for (const OBJIndex& index : triangle)
                    {
                        const auto iterator = vertexLookup.find(index);
                        if (iterator != vertexLookup.end())
                        {
                            indices.push_back(iterator->second);
                            continue;
                        }

                        Vertex vertex {};
                        if (index.Position >= 0)
                        {
                            const glm::vec3& position = positions[index.Position];
                            vertex.Position[0] = position.x;
                            vertex.Position[1] = position.y;
                            vertex.Position[2] = position.z;
                        }
                        if (index.Normal >= 0)
                        {
                            const glm::vec3& normal = normals[index.Normal];
                            vertex.Normal[0] = normal.x;
                            vertex.Normal[1] = normal.y;
                            vertex.Normal[2] = normal.z;
                        }
                        else
                        {
                            vertex.Normal[0] = fallbackNormal.x;
                            vertex.Normal[1] = fallbackNormal.y;
                            vertex.Normal[2] = fallbackNormal.z;
                        }
                        if (index.TexCoord >= 0)
                        {
                            const glm::vec2& texCoord = texCoords[index.TexCoord];
                            vertex.TexCoord[0] = texCoord.x;
                            vertex.TexCoord[1] = texCoord.y;
                        }

                        const uint32_t vertexIndex = static_cast<uint32_t>(vertices.size());
                        vertices.push_back(vertex);
                        vertexLookup.emplace(index, vertexIndex);
                        indices.push_back(vertexIndex);
                    }
                }
            }
        }

        if (vertices.empty() || indices.empty())
        {
            COLOSSUS_WARN("OBJ import produced no geometry: " + path.string());
            return nullptr;
        }

        return CreateRef<Mesh>(vertices, indices);
    }
}
