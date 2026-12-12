#include "Camera.h"

#include <QtMath>
#include <QDebug>

Camera::Camera()
    : m_target(0.0f, 0.0f, 0.0f),
    m_panOffset(0.0f, 0.0f, 0.0f),
    m_distance(10.0f),
    m_rotation(),
    m_width(1),
    m_height(1)
{
}

Camera::~Camera()
{
}

void Camera::setViewportSize(int width, int height)
{
    m_width = qMax(width, 1);
    m_height = qMax(height, 1);
}

void Camera::rotate(float deltaX, float deltaY)
{
    const float rotationSpeed = 0.8f;

    // Horizontal mouse movement → world Y axis
    QQuaternion yawRotation =
        QQuaternion::fromAxisAndAngle(
            QVector3D(0.0f, 1.0f, 0.0f),
            -deltaX * rotationSpeed
        );

    // Camera's local X axis
    QVector3D localRight =
        m_rotation.rotatedVector(
            QVector3D(1.0f, 0.0f, 0.0f)
        );

    // Vertical mouse movement → local X axis
    QQuaternion pitchRotation =
        QQuaternion::fromAxisAndAngle(
            localRight,
            -deltaY * rotationSpeed
        );

    m_rotation =
        pitchRotation *
        yawRotation *
        m_rotation;

    m_rotation.normalize();
}

//void Camera::zoom(float delta)
//{
//    const float zoomSpeed = 0.001f;
//
//    // Convert wheel delta into a small zoom factor
//    float zoomFactor =
//        1.0f - delta * zoomSpeed;
//
//    // Prevent invalid / extreme values
//    zoomFactor = qBound(
//        0.8f,
//        zoomFactor,
//        1.2f
//    );
//
//    m_distance *= zoomFactor;
//
//    // Keep camera within reasonable limits
//    m_distance = qBound(
//        0.5f,
//        m_distance,
//        1000.0f
//    );
//}
void Camera::zoom(float delta)
{
    const float zoomSpeed = 0.001f;

    float zoomFactor = 1.0f - delta * zoomSpeed;
    zoomFactor = qBound(0.8f, zoomFactor, 1.2f);

    const float oldDistance = m_distance;

    m_distance *= zoomFactor;
    m_distance = qBound(0.5f, m_distance, 1000.0f);

    // Scale pan offset with camera distance to reduce visual drift.
    if (oldDistance > 0.0f)
    {
        m_panOffset *= m_distance / oldDistance;
    }
}

void Camera::pan(float deltaX, float deltaY)
{
    constexpr float verticalFov = 45.0f;
    constexpr float panSensitivity = 1.0f;

    const float fovRadians = qDegreesToRadians(verticalFov);

    const float worldUnitsPerPixel =
        (2.0f * m_distance * std::tan(fovRadians * 0.5f)) /
        static_cast<float>(m_height);

    const float panScale = worldUnitsPerPixel * panSensitivity;

    // Pan in camera-local screen coordinates.
    m_panOffset.setX(
        m_panOffset.x() - deltaX * panScale);

    m_panOffset.setY(
        m_panOffset.y() + deltaY * panScale);
}

void Camera::setTarget(const QVector3D& target)
{
    m_target = target;
    m_panOffset = QVector3D(0.0f, 0.0f, 0.0f);
}

QVector3D Camera::target() const
{
    return m_target;
}

void Camera::setDistance(float distance)
{
    m_distance = qBound(
        0.5f,
        distance,
        1000.0f
    );
}

float Camera::distance() const
{
    return m_distance;
}

void Camera::fitView()
{
    m_panOffset = QVector3D(0.0f, 0.0f, 0.0f);

    m_distance = 10.0f;
    m_rotation = QQuaternion();
}

QMatrix4x4 Camera::viewMatrix() const
{
    // Pan offset plus camera distance, in camera-local coordinates.
    const QVector3D localOffset =
        m_panOffset +
        QVector3D(0.0f, 0.0f, m_distance);

    // Rotate the camera offset around the model center.
    const QVector3D position =
        m_target + m_rotation.rotatedVector(localOffset);

    // The viewing target also follows the camera-local pan offset.
    const QVector3D lookTarget =
        m_target + m_rotation.rotatedVector(m_panOffset);

    const QVector3D up =
        m_rotation.rotatedVector(
            QVector3D(0.0f, 1.0f, 0.0f));

    QMatrix4x4 matrix;
    matrix.lookAt(position, lookTarget, up);

    return matrix;
}

QMatrix4x4 Camera::projectionMatrix() const
{
    QMatrix4x4 matrix;

    float aspectRatio =
        static_cast<float>(m_width) /
        static_cast<float>(m_height);

    matrix.perspective(
        45.0f,
        aspectRatio,
        0.1f,
        1000.0f
    );

    return matrix;
}