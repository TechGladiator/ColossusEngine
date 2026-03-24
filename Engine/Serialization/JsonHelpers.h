#pragma once

#include <glm/glm.hpp>
#include <nlohmann/json.hpp>

namespace Colossus
{
    inline nlohmann::json SerializeVec3(const glm::vec3& vector)
    {
        return {vector.x, vector.y, vector.z};
    }

    inline nlohmann::json SerializeVec4(const glm::vec4& vector)
    {
        return {vector.x, vector.y, vector.z, vector.w};
    }

    inline glm::vec3 DeserializeVec3(const nlohmann::json& json)
    {
        return {json[0].get<float>(), json[1].get<float>(), json[2].get<float>()};
    }

    inline glm::vec4 DeserializeVec4(const nlohmann::json& json)
    {
        return {json[0].get<float>(), json[1].get<float>(), json[2].get<float>(), json[3].get<float>()};
    }
}
