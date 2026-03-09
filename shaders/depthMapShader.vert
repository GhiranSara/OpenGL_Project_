#version 410 core
layout (location = 0) in vec3 vPosition;

uniform mat4 lightSpaceTrMatrix;
uniform mat4 model;

uniform float time;
uniform bool vantOn;
uniform bool isVegetation;
uniform float windStrengthFactor;

void main()
{
    vec3 modifiedPos = vPosition;
    if(vantOn && isVegetation){
           float strength = 0.07;
           float speed = 2.0;
           float actualSt = strength * windStrengthFactor;
           modifiedPos.x += sin(time * speed + vPosition.y) * actualSt * vPosition.y;
           modifiedPos.z += cos(time * speed * 0.7 + vPosition.y) * actualSt * vPosition.y;
    }
    gl_Position = lightSpaceTrMatrix * model * vec4(modifiedPos, 1.0);
}