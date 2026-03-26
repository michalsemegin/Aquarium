//
//  VertexArray.hpp
//  projektOpenGL
//
//  Created by Michal on 18/04/2025.
//

#ifndef VertexArray_hpp
#define VertexArray_hpp

#include <stdio.h>
#include "VertexBuffer.hpp"

class VertexBufferLayout;

class VertexArray {
private:
    unsigned int m_RendererID;
    
public:
    VertexArray();
    ~VertexArray();
    
    void AddBuffer(const VertexBuffer& vb, const VertexBufferLayout& layout);
    
    void Bind() const;
    
    void UnBind() const;
};

#endif /* VertexArray_hpp */
