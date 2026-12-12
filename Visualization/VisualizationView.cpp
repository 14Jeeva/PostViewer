#include "VisualizationView.h"
#include "Renderer.h"
#include "ViewData.h"

#include <QDebug>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QKeyEvent>

VisualizationView::VisualizationView(QWidget* parent) : QOpenGLWidget(parent), m_viewData(new ViewData()), m_renderer(new Renderer()), m_rotating(false), m_panning(false)
{
    setMinimumSize(400, 300);
    setFocusPolicy(Qt::StrongFocus);
}

VisualizationView::~VisualizationView()
{
    makeCurrent();

    if (m_renderer)
        m_renderer->cleanup();

    doneCurrent();

    delete m_renderer;
    delete m_viewData;
}

void VisualizationView::initializeGL()
{
    if (!m_renderer->initialize())
    {
        qDebug() << "Renderer initialization failed.";
    }

    m_renderer->setViewData(m_viewData);
}

void VisualizationView::resizeGL(int width, int height)
{
    m_renderer->resize(width, height);
}

void VisualizationView::paintGL()
{
    m_renderer->render();
}

void VisualizationView::mousePressEvent(QMouseEvent* event)
{
    m_lastMousePosition = event->position().toPoint();

    // Ctrl + Left Mouse → Orbit
    if (event->button() == Qt::LeftButton && event->modifiers().testFlag(Qt::ControlModifier))
    {
        m_panning = false;
        m_rotating = true;
        event->accept();
        return;
    }

    // Middle Mouse → Pan
    if (event->button() == Qt::RightButton && event->modifiers().testFlag(Qt::ControlModifier))
    {
        m_rotating = false;
        m_panning = true;
        event->accept();
        return;
    }

    QOpenGLWidget::mousePressEvent(event);
}

void VisualizationView::mouseMoveEvent(QMouseEvent* event)
{
    QPoint currentPosition = event->position().toPoint();
    QPoint delta = currentPosition - m_lastMousePosition;
    m_lastMousePosition = currentPosition;

    // Orbit
    if (m_rotating)
    {
        m_renderer->rotateCamera(delta.x(),delta.y());
        update();
        event->accept();
        return;
    }

    // Pan
    if (m_panning)
    {
        m_renderer->panCamera(delta.x(),delta.y());
        update();
        event->accept();
        return;
    }

    QOpenGLWidget::mouseMoveEvent(event);
}

void VisualizationView::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        m_rotating = false;
        event->accept();
        return;
    }

    if (event->button() == Qt::RightButton && event->modifiers().testFlag(Qt::ControlModifier))
    {
        m_panning = false;
        event->accept();
        return;
    }

    QOpenGLWidget::mouseReleaseEvent(event);
}

void VisualizationView::wheelEvent(QWheelEvent* event)
{
    QPoint angleDelta =
        event->angleDelta();

    if (angleDelta.y() != 0)
    {
        m_renderer->zoomCamera(angleDelta.y());
        update();
    }

    event->accept();
}

void VisualizationView::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_F)
    {
        m_renderer->fitCamera();
        update();
        event->accept();
        return;
    }

    QOpenGLWidget::keyPressEvent(event);
}

ViewData* VisualizationView::GetViewData()
{
    return m_viewData;
}

