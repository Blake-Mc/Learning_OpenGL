#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#include "Renderer.h"

#include "VertexArray.h"
#include "VertexBuffer.h"
#include"VertexBufferLayout.h"
#include "IndexBuffer.h"
#include "Shader.h"


int main(void)
{
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    glfwSwapInterval(1); //monitor vSync

    if (glewInit() != GLEW_OK())
        std::cout << "Error" << std::endl;


    std::cout << glGetString(GL_VERSION) << std::endl;
    {

        float positions[] = {
            -0.5f,-0.5f,
             0.5f,-0.5f,
            0.5f,0.5f,
            -0.5,0.5,
        };

        unsigned int indicies[] = {
            0,1,2, //1st triangle
            2,3,0 //2nd triangle
        };
        

        VertexArray va;
        VertexBuffer vb(positions,4*2*sizeof(float));


        VertexBufferLayout layout;
        layout.Push<float>(2);
        va.AddBuffer(vb,layout);
        va.Bind();
        

        IndexBuffer ib(indicies, 6);

        Shader shader("res/Shaders/Basic.shader");
        shader.Bind();


        //moves shader program to run on CPU instead of GPU
        shader.SetUniform4f("u_color", 0.2f, 0.3f, 0.8f, 1.0f);

        //unbind everything (Vertex array,shader, vertex buffer, and index buffer)
        GLCall(glBindVertexArray(0));

        vb.UnBind();
        vb.UnBind();
        ib.UnBind();
        shader.UnBind();    


        Renderer renderer;

        float r = 0.0f;
        float increment = 0.05f;
        /* Loop until the user closes the window */
        while (!glfwWindowShouldClose(window))
        {
            /* Render here */
            renderer.Clear();

            shader.Bind();
            shader.SetUniform4f("u_color", r, 0.3f, 0.8f, 1.0f);

            renderer.Draw(va,ib,shader);

            if (r > 1.0f)
                increment = -0.05f;
            else if (r < 0.0f)
                increment = 0.05f;

            r += increment;

            /* Swap front and back buffers */
            glfwSwapBuffers(window);

            /* Poll for and process events */
            glfwPollEvents();
        }

    }
    

    glfwTerminate();
    return 0;
}