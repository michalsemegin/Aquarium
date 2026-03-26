//
//  Camera.hpp
//  projektOpenGL
//
//  Created by Michal on 12/05/2025.
//

#ifndef Camera_hpp
#define Camera_hpp

#include <stdio.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

class Camera {
private:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    float yaw;
    float pitch;
    float speed;
    float sensitivity;
    
public:
    Camera(glm::vec3 startPos = glm::vec3(0.0f, 0.1f, 4.0f),
               glm::vec3 startUp = glm::vec3(0.0f, 1.0f, 0.0f),
           float startYaw = -90.0f, float startPitch = -5.0f);
    
    glm::mat4 GetViewMatrix() const;
    
    void ProcessKeyboard(char direction, float deltaTime);
    
    void ProcessMouseMovement(float xoffset, float yoffset);
    
    glm::vec3 GetPosition() const;
    
private:
    void updateCameraVectors();
};

#endif /* Camera_hpp */
