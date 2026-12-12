#pragma once

#include "VisualizationDLLExport.h"

class QOpenGLShaderProgram;

class VISUALIZATION_API Shader
{
public:
    Shader();
    ~Shader();

    bool initialize();

    QOpenGLShaderProgram* program() const;

private:
    QOpenGLShaderProgram* m_program;
};