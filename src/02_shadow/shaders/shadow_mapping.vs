#version 450 core
precision mediump float;

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 u_projection;
uniform mat4 u_view;
uniform mat4 u_model;
uniform mat4 uLightMat;

out vec3 vPosition; // world space
out vec3 vNormal; // world space
out vec2 vTexCoord;
out vec4 vPositionLightSpace;

void main()
{
    vPosition = vec3(u_model * vec4(aPosition, 1.0));
    vNormal = transpose(inverse(mat3(u_model))) * aNormal;
    vTexCoord = aTexCoord;
    vPositionLightSpace = uLightMat * vec4(vPosition, 1.0);
    gl_Position = u_projection * u_view * u_model * vec4(aPosition, 1.0);
}