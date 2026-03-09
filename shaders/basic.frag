#version 410 core

in vec3 fPosition;
in vec3 fNormal;
in vec2 fTexCoords;

out vec4 fColor;

//matrices
uniform mat4 model;
uniform mat4 view;
uniform mat3 normalMatrix;
//lighting
uniform vec3 lightDir;
uniform vec3 lightColor;
// textures
uniform sampler2D diffuseTexture;
uniform sampler2D specularTexture;
//pt felninare
uniform vec3 lightPosEye[6];
uniform vec3 lightDirEye;
//pt lampile atasate de pereti
uniform vec3 pointLightLampa[5];
//pt masina
uniform vec3 carFaruriFataPos[2];
uniform vec3 carFaruriSpatePos[2];
uniform vec3 carFaruriDir;
uniform bool isVegetation;

//ceata
uniform int fogOn;
//components
vec3 ambient;
float ambientStrength = 0.2f;
vec3 diffuse;
vec3 specular;
float specularStrength = 0.5f;

float constant=1.0f;
float linear=0.045f;
float quadratic=0.0075f;
vec3 gNormal;
vec3 gLightDir;

//umbre
uniform sampler2D shadowMap;
in vec4 fragPosLightSpace;
uniform int umbra;
//noapte
uniform float lightIntensity;
void computeDirLight()
{
    //compute eye space coordinates
   // vec4 fPosEye = view * model * vec4(fPosition, 1.0f);
    vec4 fPosEye=view*vec4(fPosition,1.0f);
    vec3 normalEye = normalize(normalMatrix * fNormal);

    //normalize light direction
    vec3 lightDirN = vec3(normalize(view * vec4(lightDir, 0.0f)));

    //compute view direction (in eye coordinates, the viewer is situated at the origin
    vec3 viewDir = normalize(- fPosEye.xyz);

    //compute ambient light
    ambient = ambientStrength * lightColor;

    //compute diffuse light
    diffuse = max(dot(normalEye, lightDirN), 0.0f) * lightColor;

    //compute specular light
    vec3 reflectDir = reflect(-lightDirN, normalEye);
    float specCoeff = pow(max(dot(viewDir, reflectDir), 0.0f), 32);
    specular = specularStrength * specCoeff * lightColor;
}

vec3 computePointLight(vec3 posEye){
   //vec4 fPosEye=view*model*vec4(fPosition, 1.0f);
   vec4 fPosEye=view*vec4(fPosition,1.0f);
   vec3 normalEye=normalize(normalMatrix*fNormal);
   vec3 lightDirN=normalize(posEye-fPosEye.xyz);
   vec3 viewDir=normalize(-fPosEye.xyz);

   vec3 lampColor=vec3(1.0f,0.7f,0.3f);

   float dist = length(posEye-fPosEye.xyz);
   float attenuation=1.0f/(constant+linear*dist+quadratic*(dist*dist));

   vec3 diff=max(dot(normalEye,lightDirN),0.0f)*lampColor;

   vec3 reflectDir=reflect(-lightDirN,normalEye);
   float specCoeff=pow(max(dot(viewDir,reflectDir),0.0f),32);
   vec3 spec=specularStrength*specCoeff*lampColor;

   return (diff+spec)*attenuation;
}

vec3 computeSpotLight(vec3 posEye) {
    vec4 fPosEye=view*vec4(fPosition,1.0f);
    vec3 normalEye = normalize(normalMatrix * fNormal);
    vec3 lightDirN = normalize(posEye - fPosEye.xyz);
    vec3 viewDir=normalize(-fPosEye.xyz);
    vec3 spotDir=normalize(lightDirEye);

    float theta = dot(-lightDirN, spotDir);
    float cutOff = cos(radians(12.5f));
    float outerCutOff = cos(radians(17.5f));

    float epsilon = cutOff - outerCutOff;
    float spotIntensity = clamp((theta - outerCutOff) / epsilon, 0.0f, 1.0f);

    vec3 lampColor = vec3(1.0f, 0.7f, 0.3f);
    float dist = length(posEye - fPosEye.xyz);
    float attenuation = 1.0f / (1.0f + 0.045f * dist + 0.0075f * (dist * dist));
    vec3 diff = max(dot(normalEye, lightDirN), 0.0f) * lampColor;
    //specular
    vec3 reflectDir=reflect(-lightDirN,normalEye);
    float specCoeff=pow(max(dot(viewDir,reflectDir),0.0f),32);
    vec3 spec=specularStrength * specCoeff * lampColor;

    return (diff+spec)*attenuation * spotIntensity;
}
vec3 computeCustomSpotLight(vec3 posEye, vec3 dirEye, vec3 color) {
    vec4 fPosEye=view*vec4(fPosition,1.0f);
    vec3 normalEye = normalize(normalMatrix * fNormal);
    vec3 lightDirN = normalize(posEye - fPosEye.xyz);

    float theta = dot(-lightDirN, normalize(dirEye));
    float cutOff = cos(radians(20.0f));
    float outerCutOff = cos(radians(30.0f));

    float epsilon = cutOff - outerCutOff;
    float spotIntensity = clamp((theta - outerCutOff) / epsilon, 0.0f, 1.0f);
    float dist = length(posEye - fPosEye.xyz);
    float attenuation = 1.0f / (1.0f + 0.1f * dist + 0.002f * (dist * dist));
    vec3 diff = max(dot(normalEye, lightDirN), 0.0f) * color;
    vec3 viewDir = normalize(-fPosEye.xyz);
    vec3 reflectDir = reflect(-lightDirN, normalEye);
    float specCoeff = pow(max(dot(viewDir, reflectDir), 0.0f), 32);
    vec3 spec = 0.5f * specCoeff * color;

    return (diff + spec) * attenuation * spotIntensity;
}

float computeShadow() {
    vec3 normalizedCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    normalizedCoords = normalizedCoords * 0.5 + 0.5;

    if (normalizedCoords.z > 1.0f) return 0.0f;

    float closestDepth = texture(shadowMap, normalizedCoords.xy).r;
    float currentDepth = normalizedCoords.z;

    float bias = 0.01f;
    float shadow = currentDepth - bias > closestDepth ? 1.0f : 0.0f;

    return shadow;
}

void main()
{
    vec4 diffuseColor = texture(diffuseTexture, fTexCoords);
    if (isVegetation && diffuseColor.a < 0.5) {
        discard;
    }

    computeDirLight();

    vec3 baseColor = diffuseColor.rgb;

    vec3 totalSpotlight = vec3(0.0f);
    for(int i = 0; i < 6; i++){
       totalSpotlight += computeSpotLight(lightPosEye[i]);
    }

    vec3 totalPointLight = vec3(0.0f);
    for(int i = 0; i < 5; i++) {
      totalPointLight += computePointLight(pointLightLampa[i]);
    }

    vec3 carLights = vec3(0.0f);
    for(int i = 0; i < 2; i++) {
      carLights += computeCustomSpotLight(carFaruriFataPos[i], carFaruriDir, vec3(1.0f, 1.0f, 0.9f));
      carLights += computeCustomSpotLight(carFaruriSpatePos[i], -carFaruriDir, vec3(1.0f, 0.0f, 0.0f));
    }
    //float shadow = computeShadow();
    float shadow=0.0;
    if(umbra == 1){
      shadow=computeShadow();
    }
    vec3 sunLighting = (1.0f - shadow) * diffuse*lightIntensity;
    vec3 adjustedAmbient = ambient * lightIntensity;
    vec3 localLights = totalSpotlight + totalPointLight + carLights;
    vec3 finalColor = min((adjustedAmbient + sunLighting + localLights) * baseColor, 1.0f);
    if(fogOn == 1) {
         float dist = length(view * vec4(fPosition, 1.0f));
         float fogDensity = 0.02f;
         float fogFactor = exp(-pow(dist * fogDensity, 2));
         fogFactor = clamp(fogFactor, 0.0, 1.0);
         //sa intunec si noaptea
         vec3 fogColor = vec3(0.5f, 0.5f, 0.5f) * max(lightIntensity, 0.2f);
         fColor = vec4(mix(fogColor, finalColor, fogFactor), 1.0f);
    } else {
         fColor = vec4(finalColor, 1.0f);
    }
}