#include "Shader.h"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#include "Renderer.h"



enum class shaderType
{
    None = -1, VERTEX = 0, FRAGEMENT = 1
};

Shader::Shader(const std::string& filepath)
	:m_FilePath(filepath), m_RenderID(0)
{
    shaderProgramSource source = ParseShader(filepath);
    m_RenderID = CreateShader(source.VertxSource, source.FragmentSource);
}

Shader::~Shader()
{
    GLCall(glDeleteProgram(m_RenderID));
}

shaderProgramSource Shader::ParseShader(const std::string& filePath)
{
    std::ifstream stream(filePath); //open file

    std::string line;
    std::stringstream ss[2];
    shaderType type = shaderType::None;
    while (getline(stream, line))
    {
        if (line.find("#shader") != std::string::npos)
        {
            if (line.find("vertx") != std::string::npos)
                type = shaderType::VERTEX;
            else if (line.find("fragment") != std::string::npos)
                type = shaderType::FRAGEMENT;
        }
        else
        {
            ss[(int)type] << line << '\n';
        }
    }
    return { ss[0].str(), ss[1].str() };
}

//strings are source code
unsigned int Shader::CreateShader(const std::string& vertexShader, const std::string& FragmentShader)
{
    unsigned int program = glCreateProgram(); //returns unsigned int
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, FragmentShader);

    GLCall(glAttachShader(program, vs));
    GLCall(glAttachShader(program, fs));
    GLCall(glLinkProgram(program));
    GLCall(glValidateProgram(program));
    
    GLCall(glDeleteShader(vs));
    GLCall(glDeleteShader(fs));

    return program;
}

unsigned int Shader::CompileShader(unsigned int type, const std::string& source)
{
    unsigned int id = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);


    //error handling
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE)
    {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* message = (char*)alloca(length * sizeof(char));
        glGetShaderInfoLog(id, length, &length, message);
        std::cout << "failed to compile shader" << (type == GL_VERTEX_SHADER ? "vertex" : "Fragment") << " shader" << std::endl;
        std::cout << message << std::endl;
        glDeleteShader(id);
    }

    return id;
}

void Shader::Bind() const
{
    GLCall(glUseProgram(m_RenderID));
}

void Shader::UnBind() const
{
    GLCall(glUseProgram(0));
}

void Shader::SetUniform4f(const std::string& name, float v0, float v1, float v2, float v3)
{
    GLCall(glUniform4f(GetUniformLocation(name), v0, v1, v2, v3));
}

int Shader::GetUniformLocation(const std::string& name)
{
    if (m_UniformLocationCache.find(name) != m_UniformLocationCache.end())
        return m_UniformLocationCache[name];


    GLCall(int location = glGetUniformLocation(m_RenderID, name.c_str()));
    if (location == -1)
        std::cout << "Warning: uniform " << name << " doesn't exist" << std::endl;

    m_UniformLocationCache[name] = location;
    return location;
}
