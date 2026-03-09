#version 410 core

layout(location=0) in vec3 vPosition;
layout(location=1) in vec3 vNormal;
layout(location=2) in vec2 vTexCoords;

out vec3 fPosition;
out vec3 fNormal;
out vec2 fTexCoords;
//out vec4 fPosLightSpace;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
//uniform mat4 lightSpaceTrMatrix;

uniform float time;
uniform bool vantOn;
uniform bool isVegetation;
uniform float windStrengthFactor;

//umbre
uniform mat4 lightSpaceTrMatrix;
out vec4 fragPosLightSpace;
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
    fPosition = vec3(model * vec4(modifiedPos, 1.0f));
   // fNormal = vNormal;
    fNormal=normalize(mat3(model)*vNormal);
    fTexCoords = vTexCoords;
    fragPosLightSpace = lightSpaceTrMatrix * model * vec4(modifiedPos, 1.0);
    gl_Position = projection * view * model * vec4(modifiedPos, 1.0);
}
