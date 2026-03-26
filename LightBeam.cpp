//
//  LightBeam.cpp
//  projektOpenGL
//
//  Created by Michal on 03/06/2025.
//

#include "LightBeam.hpp"
#include <glm/gtc/matrix_transform.hpp>

LightBeam::LightBeam(const std::string& filePath) : texture(filePath) {
    
    float vertices[] {
        -3.0f, 0.0f, -3.0f,   0.0f, 0.0f,
        3.0f, 0.0f, -3.0f,   1.0f, 0.0f,
        3.0f, 0.0f,  3.0f,   1.0f, 1.0f,
        -3.0f, 0.0f,  3.0f,   0.0f, 1.0f
    };
    
    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };
    
    vb = std::make_unique<VertexBuffer>(vertices, sizeof(vertices));
    ib = std::make_unique<IndexBuffer>(indices, 6);
    
    VertexBufferLayout layout;
    layout.Push<float>(3);
    
    va.Bind();
    va.AddBuffer(*vb, layout);
}

void LightBeam::Draw(Shader &shader, const glm::mat4 &view, const glm::mat4 &projection, const glm::vec3 &position) {
    shader.Bind();
    texture.Bind(0);
    shader.SetUniform1i("u_BeamTex", 0);
    
    glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
    model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1,0,0));
    model = glm::scale(model, glm::vec3(1.0f));
    
    shader.SetUniformMat4f("u_Model", model);
    shader.SetUniformMat4f("u_View", view);
    shader.SetUniformMat4f("u_Projection", projection);
    
    va.Bind();
    ib->Bind();
    
    GLCall(glEnable(GL_BLEND));
    GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
    GLCall(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr));
    
}
