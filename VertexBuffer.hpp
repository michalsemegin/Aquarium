//
//  VertexBuffer.hpp
//  projektOpenGL
//
//  Created by Michal on 28/03/2025.
//

#ifndef VertexBuffer_hpp
#define VertexBuffer_hpp

#include <stdio.h>


class VertexBuffer {
private:
    unsigned int m_RendererID;
public:
    VertexBuffer(const void* data, unsigned int size);
    ~VertexBuffer();
    
    void Bind() const;
    void Unbind() const;
};

#endif
