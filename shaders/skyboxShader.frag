#version 410 core

in vec3 textureCoordinates;
out vec4 color;

uniform samplerCube skybox;
uniform float lightIntensity;
void main()
{
    color = texture(skybox, textureCoordinates)*max(lightIntensity,0.2);
}
