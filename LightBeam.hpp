//
//  LightBeam.hpp
//  projektOpenGL
//
//  Created by Michal on 03/06/2025.
//

#ifndef LightBeam_hpp
#define LightBeam_hpp

#include "Shader.hpp"
#include "Texture.hpp"
#include "VertexArray.hpp"
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"
#include <glm/glm.hpp>
#include "VertexBufferLayout.hpp"

class LightBeam {
public:
    LightBeam(const std::string& filePath);
    void Draw(Shader& shader, const glm::mat4& view, const glm::mat4& projection, const glm::vec3& position);
    
private:
    Texture texture;
    VertexArray va;
    std::unique_ptr<VertexBuffer> vb;
    std::unique_ptr<IndexBuffer> ib;
    
};

#endif /* LightBeam_hpp */
