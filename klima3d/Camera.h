#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

class Camera {
public:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;
    
    float yaw;
    float pitch;
    float fov;
    
    float movementSpeed;
    float mouseSensitivity;
    
    Camera(glm::vec3 pos = glm::vec3(0.0f, 1.5f, 5.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
           float yaw = -90.0f,
           float pitch = 0.0f)
        : position(pos), worldUp(up), yaw(yaw), pitch(pitch),
          fov(45.0f), movementSpeed(2.5f), mouseSensitivity(0.1f)
    {
        updateCameraVectors();
    }
    
    glm::mat4 getViewMatrix() const {
        return glm::lookAt(position, position + front, up);
    }
    
    glm::mat4 getProjectionMatrix(float aspect) const {
        return glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
    }
    
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true) {
        xoffset *= mouseSensitivity;
        yoffset *= mouseSensitivity;
        
        yaw += xoffset;
        pitch += yoffset;
        
        if (constrainPitch) {
            if (pitch > 89.0f) pitch = 89.0f;
            if (pitch < -89.0f) pitch = -89.0f;
        }
        
        updateCameraVectors();
    }
    
    void setFOV(float newFov) {
        fov = newFov;
        if (fov < 1.0f) fov = 1.0f;
        if (fov > 120.0f) fov = 120.0f;
    }
    
    glm::vec3 getRayFromScreen(float mouseX, float mouseY, float screenWidth, float screenHeight) const {
        float x = (2.0f * mouseX) / screenWidth - 1.0f;
        float y = 1.0f - (2.0f * mouseY) / screenHeight;
        
        glm::vec4 rayClip = glm::vec4(x, y, -1.0f, 1.0f);
        glm::mat4 proj = getProjectionMatrix(screenWidth / screenHeight);
        glm::vec4 rayEye = glm::inverse(proj) * rayClip;
        rayEye = glm::vec4(rayEye.x, rayEye.y, -1.0f, 0.0f);
        
        glm::vec3 rayWorld = glm::vec3(glm::inverse(getViewMatrix()) * rayEye);
        return glm::normalize(rayWorld);
    }
    
    bool isFacingAwayFromAC(const glm::vec3& acPosition) const {
        glm::vec3 toAC = glm::normalize(acPosition - position);
        float dotProduct = glm::dot(front, toAC);
        return dotProduct < -0.5f;
    }
    
private:
    void updateCameraVectors() {
        glm::vec3 newFront;
        newFront.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
        newFront.y = std::sin(glm::radians(pitch));
        newFront.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
        front = glm::normalize(newFront);
        
        right = glm::normalize(glm::cross(front, worldUp));
        up = glm::normalize(glm::cross(right, front));
    }
};

#endif
