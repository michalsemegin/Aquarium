//
//  Texture.hpp
//  projektOpenGL
//
//  Created by Michal on 24/04/2025.
//

#ifndef Texture_hpp
#define Texture_hpp

#include <stdio.h>
#include "Renderer.hpp"

class Texture {
private:
    unsigned int m_RendererID;
    std::string m_FilePath;
    unsigned char* m_LocalBuffer;
    int m_Width, m_Height, m_BPP;
public:
    Texture(const std::string& path);
    ~Texture();
    
    void Bind(unsigned int slot = 0) const;
    void UnBind() const;
    
    inline int GetWidth() const {return m_Width;}
    inline int GetHeight() const {return m_Height;}
    
};

#endif /* Texture_hpp */
