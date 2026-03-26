//
//  FishFactory.cpp
//  projektOpenGL
//
//  Created by Michal on 16/05/2025.
//

#include "FishFactory.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <memory>
#include <glm/gtc/matrix_transform.hpp>

void Fish::updateModelMatrix() {
    modelMatrix = glm::translate(glm::mat4(1.0f), position);
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation), glm::vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, glm::vec3(scale));
}

Fish::Fish(MultiMeshModel* model, std::shared_ptr<Texture> texture, const glm::vec3& pos, float scale, glm::vec3 velocity, float rotation)
    : model(model), texture(texture), position(pos), scale(scale), velocity(velocity), rotation(rotation)
{
    updateModelMatrix();
}

void Fish::Draw(Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
    shader.Bind();
    texture->Bind(); // <-- poprawne, bo teraz texture to shared_ptr
    shader.SetUniformMat4f("u_Model", modelMatrix);
    shader.SetUniformMat4f("u_View", view);
    shader.SetUniformMat4f("u_Projection", projection);

    model->SetModelMatrix("rekin", modelMatrix);
    model->DrawPart("rekin", shader);
}

FishFactory::FishFactory(const std::string& modelPath, const std::vector<std::string>& texturePaths):
    model(modelPath){
    for (const std::string& path : texturePaths) {
        textures.push_back(std::make_shared<Texture>(path));
    }
}

Fish FishFactory::CreateRandomFish() {
    int textureIndex = std::rand() % textures.size();
    std::shared_ptr<Texture> tex = textures[textureIndex];

    float angle = static_cast<float>(rand() % 360);
    float radians = glm::radians(angle);
    glm::vec3 velocity = glm::vec3(sin(radians), 0.0f, cos(radians)) * 0.5f;

    float x = -4.5f + static_cast<float>(std::rand()) / RAND_MAX * 9.0f;
    float y = 0.5f + static_cast<float>(std::rand()) / RAND_MAX * 1.5f;
    float z = -4.5f + static_cast<float>(std::rand()) / RAND_MAX * 9.0f;
    float scale = 0.05f + static_cast<float>(std::rand() % 100) / 1000.0f;

    Fish fish(&model, tex, glm::vec3(x, y, z), scale, velocity, angle);
    fish.elapsedTime = static_cast<float>(std::rand() % 100) / 100.0f * fish.swimDuration;

    return fish;
}

void Fish::Avoid(const std::vector<glm::vec3>& things) {
    if (rotating) return; // unikamy zmiany kierunku w trakcie rotacji

    for (const auto& thingPos : things) {
        float distance = glm::distance(position, thingPos);
        
        if (distance < 1.0f) {
            glm::vec3 away = glm::normalize(position - thingPos);
            glm::vec3 desired = glm::normalize(velocity + away);
            glm::vec3 newVelocity = glm::normalize(glm::mix(velocity, desired, 0.1f)) * 0.5f;

            float newRot = glm::degrees(atan2(newVelocity.x, newVelocity.z));
            if (std::abs(newRot - rotation) > 10.0f) { // tylko jeśli zmiana ma sens
                targetRotation = newRot;
                rotating = true;
            }

            break;
        }
    }
}

void Fish::Update(float deltaTime, const std::vector<glm::vec3>& rocks, const std::vector<glm::vec3>& plants) {
    Avoid(rocks);
    Avoid(plants);
    
    elapsedTime += deltaTime;

    // Jeśli nie obraca się – licz czas do obrotu
    if (!rotating && elapsedTime >= swimDuration) {
        elapsedTime = 0.0f;

        // Zainicjuj płynną rotację: obróć się o 180 stopni
        targetRotation = rotation + 180.0f;
        if (targetRotation >= 360.0f) targetRotation -= 360.0f;

        rotating = true;
    }

    // Jeśli trwa obracanie
    if (rotating) {
        float deltaAngle = rotationSpeed * deltaTime;
        float diff = targetRotation - rotation;

        // Normalizuj do zakresu [-180, 180]
        if (diff > 180.0f) diff -= 360.0f;
        if (diff < -180.0f) diff += 360.0f;

        if (std::abs(diff) < deltaAngle) {
            rotation = targetRotation;
            
            rotating = false;

            float radians = glm::radians(rotation);
            velocity = glm::vec3(sin(radians), 0.0f, cos(radians)) * 0.5f;
        } else {
            rotation += (diff > 0 ? deltaAngle : -deltaAngle);
            if (rotation >= 360.0f) rotation -= 360.0f;
            if (rotation < 0.0f) rotation += 360.0f;
        }
    }

    // Przesuwaj tylko, jeśli NIE obracamy się
    if (!rotating) {
        position += velocity * deltaTime;
    }

    updateModelMatrix();
}
