#if defined (__APPLE__)
#define GLFW_INCLUDE_GLCOREARB
#define GL_SILENCE_DEPRECATION
#else
#define GLEW_STATIC
    #include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <glm/glm.hpp> //core glm functionality
#include <glm/gtc/matrix_transform.hpp> //glm extension for generating common transformation matrices
#include <glm/gtc/matrix_inverse.hpp> //glm extension for computing inverse matrices
#include <glm/gtc/type_ptr.hpp> //glm extension for accessing the internal data structure of glm types

#include "Window.h"
#include "Shader.hpp"
#include "Camera.hpp"
#include "Model3D.hpp"
#include "SkyBox.hpp"
#include <iostream>

// window
gps::Window myWindow;

// matrices
glm::mat4 model;
glm::mat4 view;
glm::mat4 projection;
glm::mat3 normalMatrix;

// light parameters
glm::vec3 lightDir;
glm::vec3 lightColor;
// shader uniform locations
GLint modelLoc;
GLint viewLoc;
GLint projectionLoc;
GLint normalMatrixLoc;
GLint lightDirLoc;
GLint lightColorLoc;
//
GLint lightPosEyeLoc;
GLint lightDirEyeLoc;
GLint pointLightPosEyeLoc;
//
GLint carFaruriFataLoc,carFaruriSpateLoc,carFaruriDirLoc;

// camera
/*gps::Camera myCamera(
    glm::vec3(0.0f, 0.0f, 3.0f),
    glm::vec3(0.0f, 0.0f, -10.0f),
    glm::vec3(0.0f, 1.0f, 0.0f));
*/
gps::Camera myCamera(
        glm::vec3(0.0f,50.0f,150.0f),
        glm::vec3(0.0f,0.0f,0.0f),
        glm::vec3(0.0f,1.0f,0.0f));
GLfloat cameraSpeed = 1.0f; //0.1f;

GLboolean pressedKeys[1024];

bool firstMouse=true;
float lastX=400;
float lastY=300;
float yaw=-90.0f;
float pitch=0.0f;
//const float sensitivity=0.1f;

// models
//gps::Model3D teapot;
gps::Model3D city;
GLfloat angle;
GLfloat carZ=26.3188f;
gps::Model3D car;
gps::Model3D frunze1,frunze2,frunze3,frunze4;
gps::Model3D spatecl;
gps::Model3D cosGunoi,cosGunoi1,cosGunoi2;
gps::Model3D stol;
gps::Model3D pisica;
gps::Model3D soricel;
gps::Model3D personaj;
gps::Model3D tufis;
gps::Model3D flori;
// shaders
gps::Shader myBasicShader;
gps::Shader skyboxShader;
gps::Shader depthMapShader;
gps::Shader rainShader;
//skybox
gps::SkyBox mySkyBox;
gps::SkyBox myNightSkyBox;
//pt ceata
bool fogEnabled=false;
GLint fogLoc;
//pt animatii
bool animatii=false;
bool vant=false;
//miscare pisica
float pisicaMiscare=0.0f;
float directiePisica=1.0f;
float vitezaPisica=1.0f;
float timp=0.0f;
float delta=0.0f;
float cerc=0.0f;
float raza=4.0f;
float vitezaCerc=100.0f;
glm::vec3 centruCerc=glm::vec3(0.0f,0.0f,0.0f);
float angleAnimatie=0.0f;

//tur
bool startCinematic = false;
float cinematicTime = 0.0f;

//umbre
GLuint shadowMapFBO;
GLuint depthMapTexture;
const unsigned int SHADOW_WIDTH = 4096, SHADOW_HEIGHT = 4096;
bool umbra=true;
//stol
bool startStol = false;
float timpStol = 0.0f;
//ploaie
bool startPloaie = false;
struct RainDrop {
    glm::vec3 position;
    float speed;
    float length;
};
const int NR_DROPS = 2000;
RainDrop rain[NR_DROPS];
GLuint rainVAO, rainVBO;
//noapte
float dayNightCycle = 0.0f;
float lightIntensity = 1.0f;
bool isDay = true;
GLenum glCheckError_(const char *file, int line)
{
    GLenum errorCode;
    while ((errorCode = glGetError()) != GL_NO_ERROR) {
        std::string error;
        switch (errorCode) {
            case GL_INVALID_ENUM:
                error = "INVALID_ENUM";
                break;
            case GL_INVALID_VALUE:
                error = "INVALID_VALUE";
                break;
            case GL_INVALID_OPERATION:
                error = "INVALID_OPERATION";
                break;
            case GL_OUT_OF_MEMORY:
                error = "OUT_OF_MEMORY";
                break;
            case GL_INVALID_FRAMEBUFFER_OPERATION:
                error = "INVALID_FRAMEBUFFER_OPERATION";
                break;
        }
        std::cout << error << " | " << file << " (" << line << ")" << std::endl;
    }
    return errorCode;
}
#define glCheckError() glCheckError_(__FILE__, __LINE__)

void windowResizeCallback(GLFWwindow* window, int width, int height) {
    fprintf(stdout, "Window resized! New width: %d , and height: %d\n", width, height);
    //TODO
}

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }

    if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS) {
            pressedKeys[key] = true;
        } else if (action == GLFW_RELEASE) {
            pressedKeys[key] = false;
        }
    }
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    //TODO
    if(firstMouse){
        lastX=xpos;
        lastY=ypos;
        firstMouse=false;
    }
    float xoffset=xpos-lastX;
    float yoffset=lastY-ypos;
    lastX=xpos;
    lastY=ypos;

    float sensitivity=0.1f;
    xoffset*=sensitivity;
    yoffset*=sensitivity;
    yaw+=xoffset;
    pitch+=yoffset;

    if(pitch>89.0f){
        pitch=89.0f;
    }
    if(pitch<-89.0f){
        pitch=-89.0f;
    }
    myCamera.rotate(pitch,yaw);
    view=myCamera.getViewMatrix();
    myBasicShader.useShaderProgram();
    glUniformMatrix4fv(viewLoc,1,GL_FALSE,glm::value_ptr(view));
}

void processMovement() {
    if(startCinematic) return;
    if (pressedKeys[GLFW_KEY_W]) {
        myCamera.move(gps::MOVE_FORWARD, cameraSpeed);
        //update view matrix
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        // compute normal matrix for teapot
        normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
    }

    if (pressedKeys[GLFW_KEY_S]) {
        myCamera.move(gps::MOVE_BACKWARD, cameraSpeed);
        //update view matrix
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        // compute normal matrix for teapot
        normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
    }

    if (pressedKeys[GLFW_KEY_A]) {
        myCamera.move(gps::MOVE_LEFT, cameraSpeed);
        //update view matrix
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        // compute normal matrix for teapot
        normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
    }

    if (pressedKeys[GLFW_KEY_D]) {
        myCamera.move(gps::MOVE_RIGHT, cameraSpeed);
        //update view matrix
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        // compute normal matrix for teapot
        normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
    }
    //coliziuni
    glm::vec3 currentPos = myCamera.getPosition();
    float groundLevel = 1.5f;
    if (currentPos.y < groundLevel) {
        currentPos.y = groundLevel;
    }
    float maxLevel = 50.0f;
    if (currentPos.y > maxLevel) {
        currentPos.y = maxLevel;
    }
    myCamera.setPosition(currentPos);
    if (!startCinematic) {
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    }
    if (pressedKeys[GLFW_KEY_Q]) {
        angle -= 1.0f;
        // update model matrix for teapot
        model = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0, 1, 0));
        // update normal matrix for teapot
        normalMatrix = glm::mat3(glm::inverseTranspose(view*model));

    }

    if (pressedKeys[GLFW_KEY_E]) {
        angle += 1.0f;
        // update model matrix for teapot
        model = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0, 1, 0));
        // update normal matrix for teapot
        normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
    }

    //mod solid
    if(pressedKeys[GLFW_KEY_1]){
        glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
    }
    if(pressedKeys[GLFW_KEY_2]){
        glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
    }
    if(pressedKeys[GLFW_KEY_3]){
        glPolygonMode(GL_FRONT_AND_BACK,GL_POINT);
    }
    //pt masina
    if(pressedKeys[GLFW_KEY_I]){
        if(carZ<100.0f) {
            carZ += 0.5f;
        }
    }
    if(pressedKeys[GLFW_KEY_K]){
        if(carZ<27.0f) {
            carZ -= 0.5f;
        }
    }
    //ceata
    if(pressedKeys[GLFW_KEY_F]){
        fogEnabled=!fogEnabled;
        myBasicShader.useShaderProgram();
        glUniform1i(fogLoc,fogEnabled);
        pressedKeys[GLFW_KEY_F]=false;
    }
    //aniamtii
    if(pressedKeys[GLFW_KEY_P]){
        animatii=!animatii;
        pressedKeys[GLFW_KEY_P]=false;
    }
    //vant
    if(pressedKeys[GLFW_KEY_V]){
        vant=!vant;
    }
    //tur
    if(pressedKeys[GLFW_KEY_C]){
        startCinematic=!startCinematic;
        cinematicTime=0.0f;
        pressedKeys[GLFW_KEY_C]=false;
    }
    //coliziuni
    if (pressedKeys[GLFW_KEY_L]) {
        glm::vec3 pos = myCamera.getPosition();
        std::cout << "Camera Pos: x=" << pos.x << " y=" << pos.y << " z=" << pos.z << std::endl;
        pressedKeys[GLFW_KEY_L] = false;
    }
    //umbra
    if(pressedKeys[GLFW_KEY_U]){
        umbra=!umbra;
        pressedKeys[GLFW_KEY_U]=false;
    }
    //stol
    if(pressedKeys[GLFW_KEY_N]){
        startStol=!startStol;
        pressedKeys[GLFW_KEY_N]=false;
    }
    //ploaie
    if(pressedKeys[GLFW_KEY_M]){
        startPloaie=!startPloaie;
        pressedKeys[GLFW_KEY_M]=false;
    }
    //noapte
    if(pressedKeys[GLFW_KEY_G]){
        lightIntensity-=0.01f;
        if(lightIntensity<0.05f) lightIntensity=0.05f;
    }
    if(pressedKeys[GLFW_KEY_H]){
        lightIntensity+=0.01f;
        if(lightIntensity>1.0f) lightIntensity=1.0f;
    }
}

void initOpenGLWindow() {
    myWindow.Create(1024, 768, "OpenGL Project Core");
}

void setWindowCallbacks() {
    glfwSetWindowSizeCallback(myWindow.getWindow(), windowResizeCallback);
    glfwSetKeyCallback(myWindow.getWindow(), keyboardCallback);
    glfwSetCursorPosCallback(myWindow.getWindow(), mouseCallback);
}

void initOpenGLState() {
    glClearColor(0.7f, 0.7f, 0.7f, 1.0f);
    glViewport(0, 0, myWindow.getWindowDimensions().width, myWindow.getWindowDimensions().height);
    glEnable(GL_FRAMEBUFFER_SRGB);
    glEnable(GL_DEPTH_TEST); // enable depth-testing
    glDepthFunc(GL_LESS); // depth-testing interprets a smaller value as "closer"
    //glEnable(GL_CULL_FACE); // cull face
    //glCullFace(GL_BACK); // cull back face
    glFrontFace(GL_CCW); // GL_CCW for counter clock-wise
}

void initModels() {
    //teapot.LoadModel("models/teapot/teapot20segUT.obj");
    //city.LoadModel("models/inceput1.obj");
    city.LoadModel("models/statice.obj");
    car.LoadModel("models/masina/masinutaaq.obj");
    spatecl.LoadModel("models/spate/cladirespate.obj");
    frunze1.LoadModel("models/frunze/frunzeinterior.obj");
    frunze2.LoadModel("models/frunze/frunzestrada1.obj");
    frunze3.LoadModel("models/frunze/frunzestrada2.obj");
    frunze4.LoadModel("models/frunze/frunzestrada3.obj");
    cosGunoi.LoadModel("models/cos/cosgunoi1.obj");
    cosGunoi1.LoadModel("models/cos/cosgunoi2.obj");
    cosGunoi2.LoadModel("models/cos/cosgunoi3.obj");
    stol.LoadModel("models/stol/stol1.obj");
    pisica.LoadModel("models/pisica/pisicuta.obj");
    soricel.LoadModel("models/soricel/soricel1.obj");
    personaj.LoadModel("models/personaj/persoana.obj");
    tufis.LoadModel("models/vegetatie/tufis.obj");
    flori.LoadModel("models/vegetatie/flori.obj");
}

void initShaders() {
    myBasicShader.loadShader(
            "shaders/basic.vert",
            "shaders/basic.frag");
    skyboxShader.loadShader("shaders/skyboxShader.vert","shaders/skyboxShader.frag");
    depthMapShader.loadShader("shaders/depthMapShader.vert","shaders/depthMapShader.frag");
    skyboxShader.useShaderProgram();
    rainShader.loadShader("shaders/ploaie.vert","shaders/ploaie.frag");
}

void initUniforms() {
    myBasicShader.useShaderProgram();

    // create model matrix for teapot
    model = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));
    modelLoc = glGetUniformLocation(myBasicShader.shaderProgram, "model");

    // get view matrix for current camera
    view = myCamera.getViewMatrix();
    viewLoc = glGetUniformLocation(myBasicShader.shaderProgram, "view");
    // send view matrix to shader
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    // compute normal matrix for teapot
    normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
    normalMatrixLoc = glGetUniformLocation(myBasicShader.shaderProgram, "normalMatrix");

    // create projection matrix
    projection = glm::perspective(glm::radians(45.0f),
                                  (float)myWindow.getWindowDimensions().width / (float)myWindow.getWindowDimensions().height,
                                  0.1f, 2000.0f); //20.0f
    projectionLoc = glGetUniformLocation(myBasicShader.shaderProgram, "projection");
    // send projection matrix to shader
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    //set the light direction (direction towards the light)
    lightDir = glm::vec3(0.0f, 1.0f, 1.0f);
    lightDirLoc = glGetUniformLocation(myBasicShader.shaderProgram, "lightDir");
    // send light dir to shader
    glUniform3fv(lightDirLoc, 1, glm::value_ptr(lightDir));

    //set light color
    lightColor = glm::vec3(1.0f, 1.0f, 1.0f); //white light
    lightColorLoc = glGetUniformLocation(myBasicShader.shaderProgram, "lightColor");
    // send light color to shader
    glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));
    //lightPosEyeLoc= glGetUniformLocation(myBasicShader.shaderProgram,"lightPosEye");
    lightPosEyeLoc= glGetUniformLocation(myBasicShader.shaderProgram,"lightPosEye");
    lightDirEyeLoc= glGetUniformLocation(myBasicShader.shaderProgram,"lightDirEye");
    //pt lampa
    pointLightPosEyeLoc= glGetUniformLocation(myBasicShader.shaderProgram,"pointLightLampa");
    //pt faruri masina
    carFaruriFataLoc= glGetUniformLocation(myBasicShader.shaderProgram,"carFaruriFataPos");
    carFaruriSpateLoc= glGetUniformLocation(myBasicShader.shaderProgram,"carFaruriSpatePos");
    carFaruriDirLoc= glGetUniformLocation(myBasicShader.shaderProgram,"carFaruriDir");
    //ceata
    fogLoc= glGetUniformLocation(myBasicShader.shaderProgram,"fogOn");
}
void initShadows() {
    glGenFramebuffers(1, &shadowMapFBO);

    glGenTextures(1, &depthMapTexture);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMapTexture, 0);

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
void initSkyBox(){
    std::vector<const GLchar*> faces;
    faces.push_back("skybox/right.tga");
    faces.push_back("skybox/left.tga");
    faces.push_back("skybox/top.tga");
    faces.push_back("skybox/bottom.tga");
    faces.push_back("skybox/back.tga");
    faces.push_back("skybox/front.tga");

    mySkyBox.Load(faces);
    //noapte
    std::vector<const GLchar*> facesNight;
    facesNight.push_back("skybox_night/posx1.jpg");
    facesNight.push_back("skybox_night/negx1.jpg");
    facesNight.push_back("skybox_night/posy1.jpg");
    facesNight.push_back("skybox_night/negy1.jpg");
    facesNight.push_back("skybox_night/posz1.jpg");
    facesNight.push_back("skybox_night/negz1.jpg");
    myNightSkyBox.Load(facesNight);

}

void renderTeapot(gps::Shader shader) {
    // select active shader program
    shader.useShaderProgram();

    //send teapot model matrix data to shader
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    //send teapot normal matrix data to shader
    glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

    // draw teapot
    //teapot.Draw(shader);
    city.Draw(shader);
   // spatecl.Draw(shader);
}

void renderCity(gps::Shader shader) {
    shader.useShaderProgram();
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "isVegetation"), 0);
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
    if (shader.shaderProgram == myBasicShader.shaderProgram) {
        glm::vec3 lightPos1[6] = {
                glm::vec3(-14.3614f, 6.16116f, 19.3668f),
                glm::vec3(-15.3255f, 7.30715f, 5.29134f),
                glm::vec3(14.5848f, 7.01083f, 22.1649f),
                glm::vec3(14.4429f, 7.06422f, 11.2446f),
                glm::vec3(14.0951f, 6.39731f, -9.4678f),
                glm::vec3(14.0107f, 6.95237f, -27.5913f)
        };

        glm::vec3 lightPosEye[6];
        for (int i = 0; i < 6; i++) {
            lightPosEye[i] = glm::vec3(view * model * glm::vec4(lightPos1[i], 1.0f));
        }
        glUniform3fv(lightPosEyeLoc, 6, glm::value_ptr(lightPosEye[0]));

        glm::vec3 lampiPerete[5] = {
                glm::vec3(14.7282f, 5.134f, -4.71391f),
                glm::vec3(19.0484f, 2.28927f, -0.402977f),
                glm::vec3(22.884f, 2.26411f, -0.49661f),
                glm::vec3(17.8281f, 5.05947f, 11.7598f),
                glm::vec3(18.0519f, 5.09251f, 17.0162f)
        };
        glm::vec3 lampiPeretePosEye[5];
        for (int i = 0; i < 5; i++) {
            lampiPeretePosEye[i] = glm::vec3(view * model * glm::vec4(lampiPerete[i], 1.0f));
        }

        glUniform3fv(pointLightPosEyeLoc, 5, glm::value_ptr(lampiPeretePosEye[0]));
        glm::vec3 lightDirEye = glm::vec3(view * model * glm::vec4(0.0f, -1.0f, 0.0f, 0.0f));
        glUniform3fv(lightDirEyeLoc, 1, glm::value_ptr(lightDirEye));

        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
        glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    }
    city.Draw(shader);
    spatecl.Draw(shader);
}

void renderLeaves(gps::Shader shader) {
    shader.useShaderProgram();
    glUniform1f(glGetUniformLocation(shader.shaderProgram, "time"), (float)glfwGetTime());
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "vantOn"), vant);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "isVegetation"), 1);

    glm::mat4 baseModel = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(baseModel));
    GLint windFactLoc = glGetUniformLocation(shader.shaderProgram, "windStrengthFactor");
    if (shader.shaderProgram == myBasicShader.shaderProgram) {
        normalMatrix = glm::mat3(glm::inverseTranspose(view * baseModel));
        glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
    }

    glUniform1f(windFactLoc, 0.2f);
    frunze1.Draw(shader);

    glUniform1f(windFactLoc, 1.0f);
    frunze2.Draw(shader);
    frunze3.Draw(shader);
    frunze4.Draw(shader);

    glUniform1i(glGetUniformLocation(shader.shaderProgram, "isVegetation"), 0);
}

void updatePisicaAnimatie(){
   if(animatii){
       cerc+=vitezaCerc*delta;
       if(cerc>360.0f) cerc-=360.0f;

   }
}

void renderPisica(gps::Shader shader){
    shader.useShaderProgram();

    //glm::mat4 modelAnim=glm::mat4(1.0f);
    glm::mat4 pisicaModelMatrix = model;
    //animatie
    //pisicaModelMatrix=glm::translate(pisicaModelMatrix,glm::vec3(0.0f,0.0f,pisicaMiscare));
    pisicaModelMatrix=glm::translate(pisicaModelMatrix,glm::vec3(0.0f,0.0f,0.0f));
   /* if(directiePisica<0){
        pisicaModelMatrix=glm::rotate(pisicaModelMatrix,glm::radians(180.0f),glm::vec3(0,1,0));
    }*/
    glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(pisicaModelMatrix));
    glm::mat3 pisicaNormalMatrix=glm::mat3(glm::inverseTranspose(view*pisicaModelMatrix));
    glUniformMatrix3fv(normalMatrixLoc,1,GL_FALSE,glm::value_ptr(pisicaNormalMatrix));
    pisica.Draw(shader);
}


void renderSoricel(gps::Shader shader){
    shader.useShaderProgram();
    glm::mat4 soricelModelMatrix = model;
    //soricelModelMatrix=glm::translate(soricelModelMatrix,glm::vec3(0.0f,0.0f,0.0f));
    soricelModelMatrix=glm::translate(soricelModelMatrix,glm::vec3(0.0f,0.0f,0.0f));
   // soricelModelMatrix=glm::rotate(soricelModelMatrix,glm::radians(-unghiSoricel+90.0f),glm::vec3(0,1,0));
    glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(soricelModelMatrix));
    glm::mat3 soricelNormalMatrix=glm::mat3(glm::inverseTranspose(view*soricelModelMatrix));
    glUniformMatrix3fv(normalMatrixLoc,1,GL_FALSE,glm::value_ptr(soricelNormalMatrix));
    soricel.Draw(shader);
}

void renderPersonaj(gps::Shader shader){
    shader.useShaderProgram();
    glm::mat4 personajModelMatrix = model;
    personajModelMatrix=glm::translate(personajModelMatrix,glm::vec3(0.0f,0.0f,0.0f));
    glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(personajModelMatrix));
    glm::mat3 personajNormalMatrix=glm::mat3(glm::inverseTranspose(view*personajModelMatrix));
    glUniformMatrix3fv(normalMatrixLoc,1,GL_FALSE,glm::value_ptr(personajNormalMatrix));
    personaj.Draw(shader);
}

void renderStol(gps::Shader shader) {
    shader.useShaderProgram();

    glm::mat4 stolModelMatrix = glm::mat4(1.0f);
    float variatieY = sin(timpStol) * 0.5f;
    stolModelMatrix = glm::translate(stolModelMatrix, glm::vec3(0.0f, variatieY, 0.0f));
    stolModelMatrix = glm::rotate(stolModelMatrix, timpStol * 0.1f, glm::vec3(0, 1, 0));
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(stolModelMatrix));
    GLint normalMatLoc = glGetUniformLocation(shader.shaderProgram, "normalMatrix");
    if (normalMatLoc != -1) {
        glm::mat3 stolNormalMatrix = glm::mat3(glm::inverseTranspose(view * stolModelMatrix));
        glUniformMatrix3fv(normalMatLoc, 1, GL_FALSE, glm::value_ptr(stolNormalMatrix));
    }
    stol.Draw(shader);
}
void renderVegetatie(gps::Shader shader){
    shader.useShaderProgram();
    //vant
    glUniform1f(glGetUniformLocation(shader.shaderProgram,"time"),(float)glfwGetTime());
    glUniform1i(glGetUniformLocation(shader.shaderProgram,"vantOn"),vant);

    glUniform1i(glGetUniformLocation(shader.shaderProgram,"isVegetation"),1);
    glm::mat4 vegetatieModelMatrix = model;
    vegetatieModelMatrix=glm::translate(vegetatieModelMatrix,glm::vec3(0.0f,0.0f,0.0f));
    glUniformMatrix4fv(modelLoc,1,GL_FALSE,glm::value_ptr(vegetatieModelMatrix));
    glm::mat3 vegetatieNormalMatrix=glm::mat3(glm::inverseTranspose(view*vegetatieModelMatrix));
    glUniformMatrix3fv(normalMatrixLoc,1,GL_FALSE,glm::value_ptr(vegetatieNormalMatrix));
    tufis.Draw(shader);
    flori.Draw(shader);

    glUniform1i(glGetUniformLocation(shader.shaderProgram,"isVegetation"),0);
}
void renderCos(gps::Shader shader){
    shader.useShaderProgram();
    glm::mat4 m = model;
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(m));
    normalMatrix = glm::mat3(glm::inverseTranspose(view * m));
    glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

    cosGunoi.Draw(shader);
    cosGunoi1.Draw(shader);
    cosGunoi2.Draw(shader);
}
void renderCar(gps::Shader shader) {
    shader.useShaderProgram();
    glm::mat4 carModelMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0, 1, 0));
    carModelMatrix = glm::translate(carModelMatrix, glm::vec3(4.1606f, -0.1f, carZ));

    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(carModelMatrix));
    if (shader.shaderProgram == myBasicShader.shaderProgram) {
        normalMatrix = glm::mat3(glm::inverseTranspose(view * carModelMatrix));
        glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
        float l = 0.6f;
        float h = 1.46561f - 1.0f;
        float d = 1.4963f - 1.0f;

        float zfata = carZ + (-22.0019f - (-26.3138f));
        float zspate = carZ + (-30.0489f - (-26.3138f));

        glm::vec3 faruriFata[2] = {
                glm::vec3(4.14904f - l, h, zfata),
                glm::vec3(4.14904f + l, h, zfata)
        };
        glm::vec3 faruriSpate[2] = {
                glm::vec3(4.14904f - l, d, zspate),
                glm::vec3(4.14904f + l, d, zspate)
        };
        glm::mat4 rotMat = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0, 1, 0));

        glm::vec3 fFataEye[2], fSpateEye[2];
        for (int i = 0; i < 2; i++) {
            fFataEye[i] = glm::vec3(view * rotMat * glm::vec4(faruriFata[i], 1.0f));
            fSpateEye[i] = glm::vec3(view * rotMat * glm::vec4(faruriSpate[i], 1.0f));
        }
        glm::vec3 dirEye = glm::vec3(view * rotMat * glm::vec4(0.0f, 0.0f, 1.0f, 0.0f));

        glUniform3fv(carFaruriFataLoc, 2, glm::value_ptr(fFataEye[0]));
        glUniform3fv(carFaruriSpateLoc, 2, glm::value_ptr(fSpateEye[0]));
        glUniform3fv(carFaruriDirLoc, 1, glm::value_ptr(dirEye));
    }

    car.Draw(shader);
}

void tur() {
    if (startCinematic) {
        cinematicTime += delta;
        glm::vec3 currentPos;
        glm::vec3 currentTarget;

        if (cinematicTime < 5.0f) {
            float t = cinematicTime / 5.0f;
            currentPos = glm::mix(glm::vec3(40.0f, 15.0f, 100.0f), glm::vec3(15.0f, 5.0f, carZ + 15.0f), t);
            currentTarget = glm::vec3(4.16f, 1.0f, carZ);
        } else if (cinematicTime < 10.0f) {
            float t = (cinematicTime - 5.0f) / 5.0f;
            currentPos = glm::mix(glm::vec3(15.0f, 5.0f, carZ + 15.0f), glm::vec3(-15.0f, 12.0f, 25.0f), t);
            currentTarget = glm::vec3(-14.0f, 2.0f, 19.0f);
        } else {
            startCinematic = false;
            cinematicTime = 0.0f;
            return;
        }

        view = glm::lookAt(currentPos, currentTarget, glm::vec3(0.0f, 1.0f, 0.0f));

    }
}

glm::mat4 computeLightSpaceTrMatrix() {
    glm::vec3 lightPos = lightDir * 100.0f;

    glm::mat4 lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 lightProjection = glm::ortho(-50.0f, 50.0f, -50.0f, 50.0f, 0.1f, 150.0f);

    return lightProjection * lightView;
}
void initRainData() {
    glGenVertexArrays(1, &rainVAO);
    glGenBuffers(1, &rainVBO);

    glBindVertexArray(rainVAO);
    glBindBuffer(GL_ARRAY_BUFFER, rainVBO);
    glBufferData(GL_ARRAY_BUFFER, NR_DROPS * 2 * 3 * sizeof(float), NULL, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}
void initRainDrops() {
    for (int i = 0; i < NR_DROPS; i++) {
        rain[i].position = glm::vec3((rand() % 100) - 50, (rand() % 50) + 10, (rand() % 100) - 50);
        rain[i].speed = 0.2f + (rand() % 100) / 250.0f;
        rain[i].length = 0.2f + (rand() % 100) / 500.0f;
    }
}
void renderRain(gps::Shader shader) {
    shader.useShaderProgram();

    std::vector<float> rainVertices;
    for (int i = 0; i < NR_DROPS; i++) {
        rainVertices.push_back(rain[i].position.x);
        rainVertices.push_back(rain[i].position.y);
        rainVertices.push_back(rain[i].position.z);
        rainVertices.push_back(rain[i].position.x);
        rainVertices.push_back(rain[i].position.y - rain[i].length);
        rainVertices.push_back(rain[i].position.z);
    }

    glBindBuffer(GL_ARRAY_BUFFER, rainVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, rainVertices.size() * sizeof(float), rainVertices.data());
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1.0f)));
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindVertexArray(rainVAO);
    glDrawArrays(GL_LINES, 0, NR_DROPS * 2);

    glDisable(GL_BLEND);
    glBindVertexArray(0);
}

void renderScene() {
    depthMapShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(depthMapShader.shaderProgram, "lightSpaceTrMatrix"), 1, GL_FALSE, glm::value_ptr(computeLightSpaceTrMatrix()));
    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
    renderCity(depthMapShader);
    renderCar(depthMapShader);
    renderPersonaj(depthMapShader);
    renderPisica(depthMapShader);
    renderSoricel(depthMapShader);
    renderStol(depthMapShader);
    renderCos(depthMapShader);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, myWindow.getWindowDimensions().width, myWindow.getWindowDimensions().height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    myBasicShader.useShaderProgram();
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniform1i(glGetUniformLocation(myBasicShader.shaderProgram, "umbra"), umbra);
    glUniform1f(glGetUniformLocation(myBasicShader.shaderProgram, "lightIntensity"), lightIntensity);
    glUniformMatrix4fv(glGetUniformLocation(myBasicShader.shaderProgram, "lightSpaceTrMatrix"), 1, GL_FALSE, glm::value_ptr(computeLightSpaceTrMatrix()));
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glUniform1i(glGetUniformLocation(myBasicShader.shaderProgram, "shadowMap"), 3);
    renderCity(myBasicShader);
    renderLeaves(myBasicShader);
    renderPisica(myBasicShader);
    renderSoricel(myBasicShader);
    renderCos(myBasicShader);
    renderStol(myBasicShader);
    renderPersonaj(myBasicShader);
    renderVegetatie(myBasicShader);
    renderCar(myBasicShader);
    //Skybox
    skyboxShader.useShaderProgram();
    glUniform1f(glGetUniformLocation(skyboxShader.shaderProgram, "lightIntensity"), lightIntensity);
    if (lightIntensity > 0.3f) {
        mySkyBox.Draw(skyboxShader, view, projection);
    } else {
        myNightSkyBox.Draw(skyboxShader, view, projection);
    }

    if(startPloaie) renderRain(rainShader);
}

void cleanup() {
    myWindow.Delete();
    //cleanup code for your own data
}

int main(int argc, const char * argv[]) {

    try {
        initOpenGLWindow();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    initOpenGLState();
    initModels();
    initShaders();
    initUniforms();
    initSkyBox();
    initShadows();
    initRainData();
    initRainDrops();
    setWindowCallbacks();

    glfwSetInputMode(myWindow.getWindow(),GLFW_CURSOR,GLFW_CURSOR_DISABLED);
    glCheckError();
    // application loop
    while (!glfwWindowShouldClose(myWindow.getWindow())) {
        //pt animatie
        if(animatii) {
            angleAnimatie += 0.01f;
        }
        if(startStol){
            timpStol+=0.005f;
        }
        if(startPloaie) {
            for (int i = 0; i < NR_DROPS; i++) {
                rain[i].position.y -= rain[i].speed;
                if (rain[i].position.y < 0.0f) {
                    rain[i].position.y = 30.0f + (rand() % 20);
                }
            }
        }
        float currentTime=glfwGetTime();
        delta=currentTime-timp;
        timp=currentTime;
        processMovement();
        updatePisicaAnimatie();

        tur();
        renderScene();

        glfwPollEvents();
        glfwSwapBuffers(myWindow.getWindow());

        glCheckError();
    }

    cleanup();

    return EXIT_SUCCESS;
}