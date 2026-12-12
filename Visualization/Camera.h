#pragma once

#include "VisualizationDLLExport.h"

#include <QMatrix4x4>
#include <QQuaternion>
#include <QVector3D>

class VISUALIZATION_API Camera
{
public:
    Camera();
    ~Camera();

    // Viewport
    void setViewportSize(int width, int height);

    // Orbit
    void rotate(float deltaX, float deltaY);

    // Zoom
    void zoom(float delta);

    // Pan
    void pan(float deltaX, float deltaY);

    // Target
    void setTarget(const QVector3D& target);
    QVector3D target() const;

    // Distance
    void setDistance(float distance);
    float distance() const;

    // Reset camera
    void fitView();

    // Matrices
    QMatrix4x4 viewMatrix() const;
    QMatrix4x4 projectionMatrix() const;

private:
    QVector3D m_target;      // Model's orbit center
    QVector3D m_panOffset;   // Pan offset in camera-local coordinates

    float m_distance;
    QQuaternion m_rotation;
    int m_width;
    int m_height;
};