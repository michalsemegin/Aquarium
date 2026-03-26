#ifndef TEXTUREDFLOOR_HPP
#define TEXTUREDFLOOR_HPP

#include "VertexArray.hpp"
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"
#include "VertexBufferLayout.hpp"
#include "Texture.hpp"
#include "Shader.hpp"
#include "Renderer.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>

class Floor {
private:
    VertexArray va;
    std::unique_ptr<VertexBuffer> vb;
    std::unique_ptr<IndexBuffer> ib;
    Texture texture;
    glm::mat4 model;

public:
    Floor(const std::string& texturePath);
    void Draw(Shader& shader, const glm::mat4& view, const glm::mat4& projection);
    void SetPosition(const glm::vec3& pos);
};

#endif // TEXTUREDFLOOR_HPP
