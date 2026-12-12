#include "Renderer.h"
#include "Shader.h"
#include "Camera.h"
#include "Gl3DReps.h"
#include "ViewData.h"
#include "Geometry.h"

#include <QOpenGLFunctions>
#include <QOpenGLContext>
#include <QtOpenGL/QOpenGLShaderProgram>
#include <QMatrix4x4>

Renderer::Renderer()
    : m_shader(nullptr),
    m_camera(nullptr),
    m_GlReps(nullptr),
    m_viewData(nullptr)
{
}

Renderer::~Renderer()
{
    delete m_shader;
    delete m_camera;
    delete m_GlReps;
}

bool Renderer::initialize()
{
    m_shader = new Shader();

    if (!m_shader->initialize())
    {
        return false;
    }

    m_camera = new Camera();
    m_GlReps = new Gl3DReps();

    m_GlReps->SetViewData(m_viewData);

    if (!m_GlReps->initialize())
        return false;

	m_GlReps->SetViewData(m_viewData);
    QOpenGLFunctions* functions =
        QOpenGLContext::currentContext()->functions();

    functions->glEnable(GL_DEPTH_TEST);

    return true;
}

void Renderer::resize(int width, int height)
{
    QOpenGLFunctions* functions =
        QOpenGLContext::currentContext()->functions();

    functions->glViewport(
        0,
        0,
        width,
        height
    );

    m_camera->setViewportSize(
        width,
        height
    );
}

void Renderer::render()
{
    QOpenGLFunctions* functions =
        QOpenGLContext::currentContext()->functions();

    functions->glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    Geometry* geometry = m_viewData
        ? m_viewData->GetGeometry()
        : nullptr;

    // Update the camera target before calculating the view matrix.
    if (geometry && geometry->m_bGeometryChanged)
    {
        BoundingBox bounds;

        if (geometry->ComputeBoundingBox(bounds))
        {
            const QVector3D center(
                static_cast<float>(
                    bounds.minX + (bounds.maxX - bounds.minX) / 2.0),
                static_cast<float>(
                    bounds.minY + (bounds.maxY - bounds.minY) / 2.0),
                static_cast<float>(
                    bounds.minZ + (bounds.maxZ - bounds.minZ) / 2.0)
            );

            m_camera->setTarget(center);
            geometry->m_bGeometryChanged = false;
        }
    }

    m_shader->program()->bind();

    QMatrix4x4 view = m_camera->viewMatrix();
    QMatrix4x4 projection = m_camera->projectionMatrix();

    m_shader->program()->setUniformValue("view", view);
    m_shader->program()->setUniformValue("projection", projection);

    m_GlReps->Draw();

    m_shader->program()->release();
}

void Renderer::zoomCamera(float delta)
{
    if (!m_camera)
        return;

    m_camera->zoom(delta);
}

void Renderer::panCamera(float deltaX, float deltaY)
{
    if (!m_camera)
        return;

    m_camera->pan(deltaX, deltaY);
}

void Renderer::fitCamera()
{
    if (!m_camera)
        return;

    m_camera->fitView();
}

void Renderer::rotateCamera(float deltaX, float deltaY)
{
    if (!m_camera)
        return;

    m_camera->rotate(deltaX, deltaY);
}

void Renderer::cleanup()
{
    if (m_GlReps)
        m_GlReps->cleanup();
}

void Renderer::setViewData(ViewData* viewData)
{
	m_viewData = viewData;

    if (m_GlReps)
        m_GlReps->SetViewData(m_viewData);
}
