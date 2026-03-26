#include "MultiMeshModel.hpp"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <iostream>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

void MeshPart::Draw(const Shader& shader) const {
    shader.Bind();
    shader.SetUniformMat4f("u_Model", modelMatrix);
    vao->Bind();
    ibo->Bind();
    GLCall(glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr));
}

MultiMeshModel::MultiMeshModel(const std::string& filepath) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(filepath,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_FlipUVs);

    if (!scene || !scene->HasMeshes() || !scene->mRootNode) {
        std::cerr << "ASSIMP ERROR: " << importer.GetErrorString() << std::endl;
        return;
    }

    for (unsigned int i = 0; i < scene->mNumMeshes; ++i) {
        aiMesh* mesh = scene->mMeshes[i];

        std::string name = mesh->mName.C_Str();
        if (name.empty())
            name = "mesh" + std::to_string(i);

        std::cout << "Loaded mesh: " << name << "\n"; // debug
        
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;

        for (unsigned int j = 0; j < mesh->mNumVertices; ++j) {
            Vertex vertex;
            vertex.Position = {
                mesh->mVertices[j].x,
                mesh->mVertices[j].y,
                mesh->mVertices[j].z
            };

            vertex.Normal = mesh->HasNormals()
                ? glm::vec3(mesh->mNormals[j].x, mesh->mNormals[j].y, mesh->mNormals[j].z)
                : glm::vec3(0.0f);

            vertex.TexCoords = mesh->HasTextureCoords(0)
                ? glm::vec2(mesh->mTextureCoords[0][j].x, mesh->mTextureCoords[0][j].y)
                : glm::vec2(0.0f);

            vertices.push_back(vertex);
        }

        for (unsigned int j = 0; j < mesh->mNumFaces; ++j) {
            aiFace face = mesh->mFaces[j];
            for (unsigned int k = 0; k < face.mNumIndices; ++k) {
                indices.push_back(face.mIndices[k]);
            }
        }

        // Tworzenie VAO, VBO, IBO
        auto vao = std::make_unique<VertexArray>();
        auto vbo = std::make_unique<VertexBuffer>(vertices.data(), vertices.size() * sizeof(Vertex));
        auto ibo = std::make_unique<IndexBuffer>(indices.data(), indices.size());

        VertexBufferLayout layout;
        layout.Push<float>(3); // pozycje
        layout.Push<float>(3); // normalne
        layout.Push<float>(2); // UV
        vao->AddBuffer(*vbo, layout);

        MeshPart part;
        part.name = name;
        part.vao = std::move(vao);
        part.vbo = std::move(vbo);
        part.ibo = std::move(ibo);
        part.indexCount = indices.size();

        m_Parts[name] = std::move(part);
    }
}

void MultiMeshModel::DrawPart(const std::string& name, const Shader& shader) const {
    auto it = m_Parts.find(name);
    if (it != m_Parts.end()) {
        it->second.Draw(shader);
    } else {
        std::cerr << "DrawPart Error: No mesh with name '" << name << "'\n";
    }
}

void MultiMeshModel::SetModelMatrix(const std::string& name, const glm::mat4& matrix) {
    auto it = m_Parts.find(name);
    if (it != m_Parts.end()) {
        it->second.modelMatrix = matrix;
    }
}
