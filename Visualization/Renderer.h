#pragma once

#include "VisualizationDLLExport.h"

class Shader;
class Camera;
class Gl3DReps;
class ViewData;
class VISUALIZATION_API Renderer
{
public:
    Renderer();
    ~Renderer();

    bool initialize();
    void resize(int width, int height);
    void render();

    void rotateCamera(float deltaX, float deltaY);
    void zoomCamera(float delta);
    void panCamera(float deltaX, float deltaY);
    void fitCamera();
    void cleanup();

    void setViewData(ViewData* viewData);

private:
    Shader* m_shader;
    Camera* m_camera;
    Gl3DReps* m_GlReps;
    ViewData* m_viewData;
};