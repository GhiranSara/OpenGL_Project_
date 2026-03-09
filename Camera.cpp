#include "Camera.hpp"

namespace gps {

    //Camera constructor
    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        //TODO
        this->cameraPosition = cameraPosition;
        this->cameraTarget = cameraTarget;
        this->cameraUpDirection = cameraUp;
        //
        this->cameraFrontDirection=glm::normalize(cameraTarget-cameraPosition);
        this->cameraRightDirection=glm::normalize(glm::cross(cameraFrontDirection,cameraUpDirection));
    }

    //return the view matrix, using the glm::lookAt() function
    glm::mat4 Camera::getViewMatrix() {
        //TODO

        return glm::lookAt(cameraPosition,cameraPosition+cameraFrontDirection /*cameraTarget*/, this->cameraUpDirection);
    }

    //update the camera internal parameters following a camera move event
    void Camera::move(MOVE_DIRECTION direction, float speed) {
        //TODO
        if(direction==MOVE_FORWARD){
            cameraPosition+=cameraFrontDirection*speed;
        }
        if(direction==MOVE_BACKWARD){
            cameraPosition-=cameraFrontDirection*speed;
        }
        if(direction==MOVE_RIGHT){
            cameraPosition+=cameraRightDirection*speed;
        }
        if(direction==MOVE_LEFT){
            cameraPosition-=cameraRightDirection*speed;
        }

        cameraTarget=cameraPosition+cameraFrontDirection;
    }

    //update the camera internal parameters following a camera rotate event
    //yaw - camera rotation around the y axis
    //pitch - camera rotation around the x axis
    void Camera::rotate(float pitch, float yaw) {
        //TODO
        glm::vec3 rotatie;
        rotatie.x=cos(glm::radians(yaw))*cos(glm::radians(pitch));
        rotatie.y=sin(glm::radians(pitch));
        rotatie.z=sin(glm::radians(yaw))*cos(glm::radians(pitch));
        this->cameraFrontDirection=glm::normalize(rotatie);
        this->cameraRightDirection=glm::normalize(glm::cross(cameraFrontDirection,cameraUpDirection));
        cameraTarget=cameraPosition+cameraFrontDirection;
    }

    glm::vec3 Camera::getPosition() {
        return this->cameraPosition;
    }
    void Camera::setPosition(glm::vec3 pos) {
        this->cameraPosition = pos;
        this->cameraTarget = this->cameraPosition + this->cameraFrontDirection;
    }
}
