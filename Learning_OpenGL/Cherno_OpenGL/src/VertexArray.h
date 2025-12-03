#pragma once

#include "VertexBuffer.h"

class VertexBufferLayout; // forrward decalred to avoid infinite inclusion

class VertexArray
{
public:

	VertexArray();
	~VertexArray();

	void AddBuffer(const VertexBuffer& vb, const VertexBufferLayout& layout );

	void Bind() const;
	void UnBind() const;

private:
	unsigned int m_RenderId;
};
