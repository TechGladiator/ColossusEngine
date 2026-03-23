#type vertex
#version 450 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Normal;
layout(location = 2) in vec2 a_TexCoord;

uniform mat4 u_ViewProjection;
uniform mat4 u_Model;

out vec3 v_WorldPosition;
out vec3 v_Normal;
out vec2 v_TexCoord;

void main()
{
    vec4 worldPosition = u_Model * vec4(a_Position, 1.0);
    v_WorldPosition = worldPosition.xyz;
    v_Normal = mat3(transpose(inverse(u_Model))) * a_Normal;
    v_TexCoord = a_TexCoord;
    gl_Position = u_ViewProjection * worldPosition;
}

#type fragment
#version 450 core

struct DirectionalLight
{
    vec3 Direction;
    vec3 Color;
    float Intensity;
};

struct PointLight
{
    vec3 Position;
    vec3 Color;
    float Intensity;
    float Range;
};

layout(location = 0) out vec4 o_Color;

in vec3 v_WorldPosition;
in vec3 v_Normal;
in vec2 v_TexCoord;

uniform DirectionalLight u_DirectionalLight;
uniform PointLight u_PointLight;
uniform vec4 u_AlbedoColor;
uniform vec3 u_CameraPosition;
uniform sampler2D u_AlbedoTexture;
uniform int u_UseTexture;
uniform int u_HasPointLight;

void main()
{
    vec3 normal = normalize(v_Normal);
    vec3 lightDir = normalize(-u_DirectionalLight.Direction);
    float diffuse = max(dot(normal, lightDir), 0.0);

    vec3 ambient = vec3(0.15);
    vec3 directionalContribution = diffuse * u_DirectionalLight.Color * u_DirectionalLight.Intensity;

    vec3 pointContribution = vec3(0.0);
    if (u_HasPointLight == 1)
    {
        vec3 pointDirection = u_PointLight.Position - v_WorldPosition;
        float distanceToPoint = length(pointDirection);
        vec3 normalizedPointDirection = distanceToPoint > 0.0001 ? pointDirection / distanceToPoint : vec3(0.0, 1.0, 0.0);
        float pointDiffuse = max(dot(normal, normalizedPointDirection), 0.0);
        float attenuation = clamp(1.0 - (distanceToPoint / max(u_PointLight.Range, 0.001)), 0.0, 1.0);
        pointContribution = pointDiffuse * u_PointLight.Color * u_PointLight.Intensity * attenuation;
    }

    vec4 sampled = u_UseTexture == 1 ? texture(u_AlbedoTexture, v_TexCoord) : vec4(1.0);
    vec3 baseColor = sampled.rgb * u_AlbedoColor.rgb;
    vec3 color = baseColor * (ambient + directionalContribution + pointContribution);
    o_Color = vec4(color, u_AlbedoColor.a);
}
