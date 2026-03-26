#include "Floor.hpp"
#include <iostream>
#include "stb_image.hpp"

Floor::Floor(const std::string& texturePath)
    : texture(texturePath), model(glm::mat4(1.0f))
{
    float vertices[] = {
        -50.0f, 0.0f, -50.0f,  0.0f, 0.0f,
        50.0f, 0.0f, -50.0f, 10.0f, 0.0f,
        50.0f, 0.0f,  50.0f, 10.0f, 10.0f,
        -50.0f, 0.0f,  50.0f,  0.0f, 10.0f
    };
    
    unsigned int indices[] = {
        0, 1, 3,
        1, 2, 3
    };
    
    va.Bind();
    vb = std::make_unique<VertexBuffer>(vertices, sizeof(vertices));
    VertexBufferLayout layout;
    layout.Push<float>(3); // position
    layout.Push<float>(2); // texCoords
    va.AddBuffer(*vb, layout);
    
    ib = std::make_unique<IndexBuffer>(indices, 6);
}

void Floor::Draw(Shader& shader, const glm::mat4& view, const glm::mat4& projection) {
    shader.Bind();
    texture.Bind();

    model = glm::mat4(1.0f);
    model = glm::scale(model, glm::vec3(30.0f, 1.0f, 30.0f));

    shader.SetUniformMat4f("u_Model", model);
    shader.SetUniformMat4f("u_View", view);
    shader.SetUniformMat4f("u_Projection", projection);

    Renderer renderer;
    renderer.Draw(va, *ib, shader);
}

void Floor::SetPosition(const glm::vec3& pos) {
    model = glm::translate(glm::mat4(1.0f), pos);
}
