//
//  MultiMeshModel.hpp
//  projektOpenGL
//
//  Created by Michal on 08/05/2025.
//

#ifndef MULTI_MESH_MODEL_HPP
#define MULTI_MESH_MODEL_HPP

#include <string>
#include <unordered_map>
#include <memory>
#include <glm/glm.hpp>
#include "VertexArray.hpp"
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"
#include "VertexBufferLayout.hpp"
#include "Shader.hpp"

struct MeshPart {
    std::string name;
    std::unique_ptr<VertexArray> vao;
    std::unique_ptr<VertexBuffer> vbo;
    std::unique_ptr<IndexBuffer> ibo;
    unsigned int indexCount;
    glm::mat4 modelMatrix = glm::mat4(1.0f); // np. do animacji

    void Draw(const Shader& shader) const;
};

class MultiMeshModel {
private:
    std::unordered_map<std::string, MeshPart> m_Parts;

public:
    MultiMeshModel(const std::string& filepath);
    void DrawPart(const std::string& name, const Shader& shader) const;
    void SetModelMatrix(const std::string& name, const glm::mat4& matrix);
};

#endif
