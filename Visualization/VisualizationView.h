#pragma once

#include <QtOpenGLWidgets/QOpenGLWidget>
#include <QPoint>

#include "VisualizationDLLExport.h"

class Renderer;
class ViewData;

class VISUALIZATION_API VisualizationView : public QOpenGLWidget
{
public:
    explicit VisualizationView(QWidget* parent = nullptr);
    ~VisualizationView();
    ViewData* GetViewData();
protected:
    void initializeGL() override;
    void resizeGL(int width, int height) override;
    void paintGL() override;

    // Mouse interaction
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    // Mouse wheel
    void wheelEvent(QWheelEvent* event) override;

    // Keyboard
    void keyPressEvent(QKeyEvent* event) override;

private:
    Renderer* m_renderer;
    QPoint m_lastMousePosition;
	ViewData* m_viewData;

    bool m_rotating;
    bool m_panning;
};