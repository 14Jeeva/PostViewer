
#pragma once

#include "VisualizationDLLExport.h"

class ViewData;
class VISUALIZATION_API Gl3DReps
{
public:
    Gl3DReps();
    ~Gl3DReps();

    bool initialize();
    void Draw();
    void cleanup();
   
    void SetViewData(ViewData* viewData);

    void DrawNodes();
    bool UpdateNodeBuffers();
    void MarkNodeBuffersDirty();

    void DrawQuads();
    void MarkQuadBuffersDirty();
    bool UpdateQuadBuffers();

    void DrawTriangles();
    bool UpdateTriangleBuffers();
    void MarkTriangleBuffersDirty();

    void DrawTetras();
    bool UpdateTetraBuffers();
    void MarkTetraBuffersDirty();

    void DrawPentas();
    bool UpdatePentaBuffers();
	void MarkPentaBuffersDirty();

    void DrawHexas();
    bool UpdateHexaBuffers();
	void MarkHexaBuffersDirty();

    void DrawPyramids();
    bool UpdatePyramidBuffers();
	void MarkPyramidBuffersDirty();

private:
    unsigned int m_vertexBuffer;
    bool m_initialized;
    ViewData* m_viewData;
    bool m_WireFrameMode;

    // Node GPU buffer
    unsigned int m_nodeVertexBuffer = 0;
    size_t m_nodeCount = 0;
    bool m_nodeBuffersDirty = true;

	//Quad buffers
    bool m_quadBuffersDirty = true;
    unsigned int m_quadTriangleEBO = 0;
    unsigned int m_quadWireEBO = 0;
    size_t m_triangleIndexCount = 0;
    size_t m_wireIndexCount = 0;

    // Triangle GPU buffers
    unsigned int m_triangleVertexBuffer = 0;
    unsigned int m_triangleFilledEBO = 0;
    unsigned int m_triangleWireEBO = 0;
    size_t m_triangleFilledIndexCount = 0;
    size_t m_triangleWireIndexCount = 0;
    bool m_triangleBuffersDirty = true;

	// Tetra GPU buffers
    unsigned int m_tetraVertexBuffer = 0;
    unsigned int m_tetraFilledEBO = 0;
    unsigned int m_tetraWireEBO = 0;
    size_t m_tetraFilledIndexCount = 0;
    size_t m_tetraWireIndexCount = 0;
    bool m_tetraBuffersDirty = true;

    // Penta GPU buffers
    unsigned int m_pentaVertexBuffer = 0;
    unsigned int m_pentaFilledEBO = 0;
    unsigned int m_pentaWireEBO = 0;
    size_t m_pentaFilledIndexCount = 0;
    size_t m_pentaWireIndexCount = 0;
    bool m_pentaBuffersDirty = true;

    // Hexa GPU buffers
    unsigned int m_hexaVertexBuffer = 0;
    unsigned int m_hexaFilledEBO = 0;
    unsigned int m_hexaWireEBO = 0;
    size_t m_hexaFilledIndexCount = 0;
    size_t m_hexaWireIndexCount = 0;
    bool m_hexaBuffersDirty = true;

    // Pyramid GPU buffers
    unsigned int m_pyramidVertexBuffer = 0;
    unsigned int m_pyramidFilledEBO = 0;
    unsigned int m_pyramidWireEBO = 0;
    size_t m_pyramidFilledIndexCount = 0;
    size_t m_pyramidWireIndexCount = 0;
    bool m_pyramidBuffersDirty = true;
};
