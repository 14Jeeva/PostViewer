#include "Shader.h"

#include <QtOpenGL/QOpenGLShaderProgram>
#include <QDebug>

Shader::Shader()
    : m_program(nullptr)
{
}

Shader::~Shader()
{
    delete m_program;
}

bool Shader::initialize()
{
    m_program = new QOpenGLShaderProgram();

    const char* vertexShaderSource = R"(
    #version 330 core

    layout (location = 0) in vec3 position;

    uniform mat4 projection;
    uniform mat4 view;

    out vec3 vertexColor;

    void main()
    {
        gl_Position =
            projection *
            view *
            vec4(position, 1.0);

        vertexColor =
            position * 0.5 + 0.5;
    }
)";

    const char* fragmentShaderSource = R"(
    #version 330 core

    in vec3 vertexColor;

    out vec4 color;

    void main()
    {
        color = vec4(vertexColor, 1.0);
    }
)";
    if (!m_program->addShaderFromSourceCode(
        QOpenGLShader::Vertex,
        vertexShaderSource))
    {
        return false;
    }

    if (!m_program->addShaderFromSourceCode(
        QOpenGLShader::Fragment,
        fragmentShaderSource))
    {
        return false;
    }

    if (!m_program->link())
    {
        return false;
    }

    return true;
}

QOpenGLShaderProgram* Shader::program() const
{
    return m_program;
}