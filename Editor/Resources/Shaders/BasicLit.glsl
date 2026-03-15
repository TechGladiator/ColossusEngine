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

layout(location = 0) out vec4 o_Color;

in vec3 v_WorldPosition;
in vec3 v_Normal;
in vec2 v_TexCoord;

uniform DirectionalLight u_DirectionalLight;
uniform vec4 u_AlbedoColor;
uniform vec3 u_CameraPosition;
uniform sampler2D u_AlbedoTexture;
uniform int u_UseTexture;

void main()
{
    vec3 normal = normalize(v_Normal);
    vec3 lightDir = normalize(-u_DirectionalLight.Direction);
    float diffuse = max(dot(normal, lightDir), 0.0);

    vec3 ambient = vec3(0.15);
    vec4 sampled = u_UseTexture == 1 ? texture(u_AlbedoTexture, v_TexCoord) : vec4(1.0);
    vec3 baseColor = sampled.rgb * u_AlbedoColor.rgb;
    vec3 color = baseColor * (ambient + diffuse * u_DirectionalLight.Color * u_DirectionalLight.Intensity);
    o_Color = vec4(color, u_AlbedoColor.a);
}
