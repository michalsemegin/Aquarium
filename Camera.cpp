//
//  Camera.cpp
//  projektOpenGL
//
//  Created by Michal on 12/05/2025.
//

#include "Camera.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


    Camera::Camera(glm::vec3 startPos, glm::vec3 startUp, float startYaw, float startPitch)
        : position(startPos), up(startUp), yaw(startYaw), pitch(startPitch), speed(2.5f), sensitivity(0.1f)
    {
        updateCameraVectors();
    }

    glm::mat4 Camera::GetViewMatrix() const {
        return glm::lookAt(position, position + front, up);
    }

    void Camera::ProcessKeyboard(char direction, float deltaTime) {
        float velocity = speed * deltaTime;
        if (direction == 'W') position += front * velocity;
        if (direction == 'S') position -= front * velocity;
        if (direction == 'A') position -= glm::normalize(glm::cross(front, up)) * velocity;
        if (direction == 'D') position += glm::normalize(glm::cross(front, up)) * velocity;
    }

    void Camera::ProcessMouseMovement(float xoffset, float yoffset) {
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        yaw   += xoffset;
        pitch += yoffset;

        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        updateCameraVectors();
    }

    glm::vec3 Camera::GetPosition() const { return position; }

    void Camera::updateCameraVectors() {
        glm::vec3 newFront;
        newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        newFront.y = sin(glm::radians(pitch));
        newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        front = glm::normalize(newFront);
    }

