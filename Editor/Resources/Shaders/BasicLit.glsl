#type vertex
#version 450 core

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec3 a_Normal;

uniform mat4 u_ViewProjection;
uniform mat4 u_Model;

out vec3 v_WorldPosition;
out vec3 v_Normal;

void main()
{
    vec4 worldPosition = u_Model * vec4(a_Position, 1.0);
    v_WorldPosition = worldPosition.xyz;
    v_Normal = mat3(transpose(inverse(u_Model))) * a_Normal;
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

uniform DirectionalLight u_DirectionalLight;
uniform vec4 u_AlbedoColor;
uniform vec3 u_CameraPosition;

void main()
{
    vec3 normal = normalize(v_Normal);
    vec3 lightDir = normalize(-u_DirectionalLight.Direction);
    float diffuse = max(dot(normal, lightDir), 0.0);

    vec3 ambient = vec3(0.15);
    vec3 color = u_AlbedoColor.rgb * (ambient + diffuse * u_DirectionalLight.Color * u_DirectionalLight.Intensity);
    o_Color = vec4(color, u_AlbedoColor.a);
}
