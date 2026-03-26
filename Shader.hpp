//
//  Shader.hpp
//  projektOpenGL
//
//  Created by Michal on 22/04/2025.
//

#ifndef Shader_hpp
#define Shader_hpp

#include <stdio.h>
#include <string>
#include <unordered_map>
#include "glm/glm.hpp"

struct ShaderProgramSource {
    std::string VertexSource;
    std::string FragmentSource;
};

class Shader {
public:
    Shader(const std::string& filepath);
    ~Shader();
    
    void Bind() const;
    void UnBind();
    
    void SetUniform1i(const std::string& name, int value);
    void SetUniform1f(const std::string& name, float value);
    void SetUniform2f(const std::string& name, const glm::vec2& value);
    void SetUniform3f(const std::string& name, float v0, float v1, float v2);
    void SetUniform3f(const std::string& name, const glm::vec3& value);
    void SetUniform4f(const std::string& name, const glm::vec4& value);
    
    void SetUniform4f(const std::string& name, float v0, float v1, float v2, float v3);
    
    void SetUniformMat3f(const std::string& name, const glm::mat3& matrix);
    void SetUniformMat4f(const std::string& name, const glm::mat4& matrix) const;
    
private:
    std::string m_FilePath;
    unsigned int m_RendererID;
    
    mutable std::unordered_map<std::string, int> m_UniformLocationCache;
    
    unsigned int CompileShader(unsigned int type, const std::string& source);
    unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader);
    ShaderProgramSource parseShader(const std::string& filePath);

    int GetUniformLocation(const std::string& name) const;
    
};

#endif /* Shader_hpp */
