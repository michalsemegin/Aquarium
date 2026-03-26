//
//  VertexArray.cpp
//  projektOpenGL
//
//  Created by Michal on 18/04/2025.
//
#include <iostream>
#include "VertexArray.hpp"
#include "Renderer.hpp"
#include "VertexBufferLayout.hpp"

VertexArray::VertexArray(){
    glGenVertexArrays(1, &m_RendererID);
}

void VertexArray::AddBuffer(const VertexBuffer &vb, const VertexBufferLayout &layout) {
    Bind();
    
    vb.Bind();
    
    const auto& elements = layout.GetElements();
    unsigned int offset = 0;
    for (unsigned int i = 0; i < elements.size(); i++) {
        const auto& element = elements[i];
//        std::cout << "Attrib[" << i << "] count: " << element.count
//                      << ", type: " << element.type
//                      << ", normalized: " << (int)element.normalized
//                      << ", offset: " << offset << std::endl;
        GLCall(glEnableVertexAttribArray(i));
        GLCall(glVertexAttribPointer(i, element.count, element.type, element.normalized, layout.GetStride(), (const void*)offset));
        offset += element.count * VertexBufferElement::GetSizeOfType(element.type);
    }

}


VertexArray::~VertexArray() { 
    GLCall(glDeleteVertexArrays(1, &m_RendererID));
}

void VertexArray::Bind() const {
    GLCall(glBindVertexArray(m_RendererID));
}


void VertexArray::UnBind() const {
    GLCall(glBindVertexArray(0));
;
}


