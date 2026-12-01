#version 330 core

layout (location = 0) in vec2 aPos;

uniform vec2 position;
uniform vec2 size;

void main()
{
    vec2 transformedPosition = aPos * size + position;

    gl_Position = vec4(transformedPosition, 0.0, 1.0);
}