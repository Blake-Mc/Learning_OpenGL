#include "Renderer.h"
#include <iostream>

void GLClearError() //clear error
{
    while (glGetError() != GL_NO_ERROR); // can write like !GL_NO_ERROR
}

bool GLLogCall(const char* function, const char* file, int line) //print error
{
    while (GLenum error = glGetError())
    {
        std::cout << "[OpenGl error] (" << error << ")" <<
            " " << file << ":" << line << std::endl;
        return false;
    }
    return true;
}

void Renderer::Draw(const VertexArray& va, const IndexBuffer& ib, const Shader& shader)
{
    shader.Bind();

    va.Bind();
    ib.Bind();

    GLCall(glDrawElements(GL_TRIANGLES, ib.GetCount(), GL_UNSIGNED_INT, nullptr)); //needs to be unsigned int
}

void Renderer::Clear() const
{
    glClear(GL_COLOR_BUFFER_BIT);
}
