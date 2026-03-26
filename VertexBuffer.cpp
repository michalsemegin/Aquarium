//
//  VertexBuffer.cpp
//  projektOpenGL
//
//  Created by Michal on 28/03/2025.
//

#include "VertexBuffer.hpp"
#include "Renderer.hpp"


void VertexBuffer::Bind() const { 
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_RendererID));
}

void VertexBuffer::Unbind() const {
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

VertexBuffer::~VertexBuffer() { 
    GLCall(glDeleteBuffers(1, &m_RendererID));
}


VertexBuffer::VertexBuffer(const void *data, unsigned int size) { 
    GLCall(glGenBuffers(1, &m_RendererID));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_RendererID));
    GLCall(glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW));
}
