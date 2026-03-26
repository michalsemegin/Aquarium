//
//  FishFactory.hpp
//  projektOpenGL
//
//  Created by Michal on 16/05/2025.
//

// FishFactory.hpp

#ifndef FishFactory_hpp
#define FishFactory_hpp

#include "Shader.hpp"
#include "Texture.hpp"
#include "MultiMeshModel.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <string>

class Fish {
private:
    MultiMeshModel* model;
    std::shared_ptr<Texture> texture;
    glm::vec3 position;
    float scale;
    glm::mat4 modelMatrix;
    glm::vec3 velocity;

public:
    float rotation;
    float swimDuration = 6.0f;   // ile sekund ryba płynie w jednym kierunku
    float elapsedTime = 0.0f;    // ile czasu już płynie w tym kierunku
    float targetRotation = 0.0f;    // docelowy kąt obrotu
    bool rotating = false;          // czy ryba aktualnie się obraca
    float rotationSpeed = 90.0f;    // stopnie na sekundę
    
    Fish(MultiMeshModel* model, std::shared_ptr<Texture> texture, const glm::vec3& pos, float scale, glm::vec3 velocity, float rotation);

    void updateModelMatrix();
    
    void Draw(Shader& shader, const glm::mat4& view, const glm::mat4& projection);
    
    void Update(float deltaTime, const std::vector<glm::vec3>& rocks, const std::vector<glm::vec3>& plants);
    
    void Avoid(const std::vector<glm::vec3>& things);
};

class FishFactory {
private:
    MultiMeshModel model;
    std::vector<std::shared_ptr<Texture>> textures;

public:
    FishFactory(const std::string& modelPath, const std::vector<std::string>& texturePaths);
    Fish CreateRandomFish();
};

#endif // FishFactory_hpp


