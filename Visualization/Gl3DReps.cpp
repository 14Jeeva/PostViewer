
#include "Gl3DReps.h"
#include "ViewData.h"
#include "Geometry.h"
#include "Vertex.h"
#include "Quad.h"
#include "Triangle.h"
#include "Tetra.h"
#include "Penta.h"
#include "Hexa.h"
#include "Pyramid.h"

#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QVector3D>
#include <QDebug>
#include <vector>


Gl3DReps::Gl3DReps()
    : m_vertexBuffer(0),
    m_initialized(false),
    m_viewData(nullptr),
    m_WireFrameMode(false)
{
}

//************************************************************************************************************************************

Gl3DReps::~Gl3DReps()
{
    // Call cleanup() while the OpenGL context is current.
    cleanup();
}

//************************************************************************************************************************************

bool Gl3DReps::initialize()
{
    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return false;

    QOpenGLFunctions* functions = context->functions();

    functions->glGenBuffers(1, &m_vertexBuffer);

    if (m_vertexBuffer == 0)
        return false;

    m_initialized = true;
    return true;
}

//************************************************************************************************************************************

void Gl3DReps::Draw()
{
    if (!m_initialized)
        return;

    DrawNodes();
    DrawQuads();
    DrawTriangles();
    DrawTetras();
    DrawHexas();
    DrawPentas();
    DrawPyramids();
}

//************************************************************************************************************************************

void Gl3DReps::cleanup()
{
    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    if (m_vertexBuffer != 0)
    {
        gl->glDeleteBuffers(1, &m_vertexBuffer);
        m_vertexBuffer = 0;
    }

    if (m_quadTriangleEBO != 0)
    {
        gl->glDeleteBuffers(1, &m_quadTriangleEBO);
        m_quadTriangleEBO = 0;
    }

    if (m_quadWireEBO != 0)
    {
        gl->glDeleteBuffers(1, &m_quadWireEBO);
        m_quadWireEBO = 0;
    }

    m_triangleIndexCount = 0;
    m_wireIndexCount = 0;
    m_quadBuffersDirty = true;
    m_initialized = false;
}

//************************************************************************************************************************************

void Gl3DReps::SetViewData(ViewData* viewData)
{
    m_viewData = viewData;
}

//************************************************************************************************************************************

void Gl3DReps::MarkNodeBuffersDirty()
{
	m_nodeBuffersDirty = true;
}

bool Gl3DReps::UpdateNodeBuffers()
{
    if (!m_viewData)
        return false;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return false;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry)
        return false;

    QOpenGLFunctions* gl = context->functions();

    if (m_nodeVertexBuffer == 0)
        gl->glGenBuffers(1, &m_nodeVertexBuffer);

    if (m_nodeVertexBuffer == 0)
        return false;

    std::vector<float> vertexData;

    const size_t vertexCount = geometry->Vertices.size();

    vertexData.reserve(vertexCount * 3);

    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
            continue;

        vertexData.push_back(static_cast<float>(vertex->x));
        vertexData.push_back(static_cast<float>(vertex->y));
        vertexData.push_back(static_cast<float>(vertex->z));
    }

    gl->glBindBuffer(GL_ARRAY_BUFFER, m_nodeVertexBuffer);

    gl->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexData.size() * sizeof(float)),
        vertexData.empty() ? nullptr : vertexData.data(),
        GL_STATIC_DRAW);

    const GLenum error = gl->glGetError();

    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (error != GL_NO_ERROR)
        return false;

    // Null Vertex pointers were skipped, so count actual stored points.
    m_nodeCount = vertexData.size() / 3;

    m_nodeBuffersDirty = false;

    return true;
}

void Gl3DReps::DrawNodes()
{
    if (!m_initialized || !m_viewData)
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    if (m_nodeBuffersDirty)
    {
        if (!UpdateNodeBuffers())
            return;
    }

    if (m_nodeVertexBuffer == 0 || m_nodeCount == 0)
        return;

    gl->glBindBuffer(GL_ARRAY_BUFFER, m_nodeVertexBuffer);

    gl->glEnableVertexAttribArray(0);

    gl->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr);

    gl->glDrawArrays(
        GL_POINTS,
        0,
        static_cast<GLsizei>(m_nodeCount));

    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}
//************************************************************************************************************************************

void Gl3DReps::MarkQuadBuffersDirty()
{
    m_quadBuffersDirty = true;
}

void Gl3DReps::DrawQuads()
{
    if (!m_initialized || !m_viewData)
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    // Rebuild GPU data only when geometry has changed.
    if (m_quadBuffersDirty)
    {
        if (!UpdateQuadBuffers())
            return;
    }

    if (m_vertexBuffer == 0)
        return;

    const size_t indexCount = m_WireFrameMode
        ? m_wireIndexCount
        : m_triangleIndexCount;

    if (indexCount == 0)
        return;

    // Select the correct index buffer.
    const unsigned int indexBuffer = m_WireFrameMode
        ? m_quadWireEBO
        : m_quadTriangleEBO;

    if (indexBuffer == 0)
        return;

    // Bind vertex data.
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    gl->glEnableVertexAttribArray(0);

    gl->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr);

    // Bind the selected index buffer.
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        indexBuffer);

    // Draw using cached GPU data.
    gl->glDrawElements(
        m_WireFrameMode ? GL_LINES : GL_TRIANGLES,
        static_cast<GLsizei>(indexCount),
        GL_UNSIGNED_INT,
        nullptr);

    // Release buffer bindings.
    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

bool Gl3DReps::UpdateQuadBuffers()
{
    // 1. Validate the renderer and OpenGL context.
    if (!m_viewData)
        return false;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return false;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry)
        return false;

    QOpenGLFunctions* gl = context->functions();

    // 2. Ensure the vertex buffer exists.
    if (m_vertexBuffer == 0)
        gl->glGenBuffers(1, &m_vertexBuffer);

    if (m_vertexBuffer == 0)
        return false;

    // 3. Prepare CPU-side data.
    std::vector<float> vertexData;
    std::vector<unsigned int> triangleIndices;
    std::vector<unsigned int> wireIndices;

    const size_t vertexCount = geometry->Vertices.size();

    vertexData.reserve(vertexCount * 3);

    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
        {
            vertexData.insert(
                vertexData.end(),
                { 0.0f, 0.0f, 0.0f });

            continue;
        }

        vertexData.push_back(static_cast<float>(vertex->x));
        vertexData.push_back(static_cast<float>(vertex->y));
        vertexData.push_back(static_cast<float>(vertex->z));
    }

    // 4. Build triangle and wireframe indices.
    triangleIndices.reserve(geometry->Quads.size() * 6);
    wireIndices.reserve(geometry->Quads.size() * 8);

    for (const Quad* quad : geometry->Quads)
    {
        if (!quad)
            continue;

        bool validQuad = true;

        for (int i = 0; i < 4; ++i)
        {
            const auto index = quad->v[i];

            if (index < 0 ||
                static_cast<size_t>(index) >= vertexCount ||
                geometry->Vertices[static_cast<size_t>(index)] == nullptr)
            {
                validQuad = false;
                break;
            }
        }

        if (!validQuad)
            continue;

        const unsigned int i0 =
            static_cast<unsigned int>(quad->v[0]);

        const unsigned int i1 =
            static_cast<unsigned int>(quad->v[1]);

        const unsigned int i2 =
            static_cast<unsigned int>(quad->v[2]);

        const unsigned int i3 =
            static_cast<unsigned int>(quad->v[3]);

        // Two triangles for the filled quad.
        triangleIndices.insert(
            triangleIndices.end(),
            { i0, i1, i2, i0, i2, i3 });

        // Four boundary edges for wireframe mode.
        wireIndices.insert(
            wireIndices.end(),
            { i0, i1, i1, i2, i2, i3, i3, i0 });
    }

    // 5. Create the element buffers if necessary.
    if (m_quadTriangleEBO == 0)
        gl->glGenBuffers(1, &m_quadTriangleEBO);

    if (m_quadWireEBO == 0)
        gl->glGenBuffers(1, &m_quadWireEBO);

    if (m_quadTriangleEBO == 0 || m_quadWireEBO == 0)
        return false;

    // 6. Upload vertex positions.
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    gl->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexData.size() * sizeof(float)),
        vertexData.empty() ? nullptr : vertexData.data(),
        GL_STATIC_DRAW);

    // 7. Upload triangle indices.
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        m_quadTriangleEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            triangleIndices.size() * sizeof(unsigned int)),
        triangleIndices.empty() ? nullptr : triangleIndices.data(),
        GL_STATIC_DRAW);

    // 8. Upload wireframe indices.
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        m_quadWireEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            wireIndices.size() * sizeof(unsigned int)),
        wireIndices.empty() ? nullptr : wireIndices.data(),
        GL_STATIC_DRAW);

    // 9. Check for OpenGL errors before accepting the update.
    const GLenum error = gl->glGetError();

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (error != GL_NO_ERROR)
        return false;

    // 10. Save index counts and mark the buffers as current.
    m_triangleIndexCount = triangleIndices.size();
    m_wireIndexCount = wireIndices.size();

    m_quadBuffersDirty = false;

    return true;
}

//************************************************************************************************************************************

void Gl3DReps::MarkTriangleBuffersDirty()
{
    m_triangleBuffersDirty = true;
}

bool Gl3DReps::UpdateTriangleBuffers()
{
    if (!m_viewData)
        return false;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return false;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry)
        return false;

    QOpenGLFunctions* gl = context->functions();

    // Create the GPU buffers when they do not exist.
    if (m_triangleVertexBuffer == 0)
        gl->glGenBuffers(1, &m_triangleVertexBuffer);

    if (m_triangleVertexBuffer == 0)
        return false;

    if (m_triangleFilledEBO == 0)
        gl->glGenBuffers(1, &m_triangleFilledEBO);

    if (m_triangleWireEBO == 0)
        gl->glGenBuffers(1, &m_triangleWireEBO);

    if (m_triangleFilledEBO == 0 ||
        m_triangleWireEBO == 0)
    {
        return false;
    }

    // CPU-side temporary containers.
    std::vector<float> vertexData;
    std::vector<unsigned int> filledIndices;
    std::vector<unsigned int> wireIndices;

    const size_t vertexCount = geometry->Vertices.size();

    vertexData.reserve(vertexCount * 3);
    filledIndices.reserve(geometry->Triangles.size() * 3);
    wireIndices.reserve(geometry->Triangles.size() * 6);

    // 1. Collect vertex positions.
    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
        {
            vertexData.insert(
                vertexData.end(),
                { 0.0f, 0.0f, 0.0f });

            continue;
        }

        vertexData.push_back(static_cast<float>(vertex->x));
        vertexData.push_back(static_cast<float>(vertex->y));
        vertexData.push_back(static_cast<float>(vertex->z));
    }

    // 2. Build filled and wireframe index arrays.
    for (const Triangle* triangle : geometry->Triangles)
    {
        if (!triangle)
            continue;

        bool validTriangle = true;

        for (int i = 0; i < 3; ++i)
        {
            const auto index = triangle->v[i];

            if (index < 0 ||
                static_cast<size_t>(index) >= vertexCount ||
                geometry->Vertices[static_cast<size_t>(index)] == nullptr)
            {
                validTriangle = false;
                break;
            }
        }

        if (!validTriangle)
            continue;

        const unsigned int i0 =
            static_cast<unsigned int>(triangle->v[0]);

        const unsigned int i1 =
            static_cast<unsigned int>(triangle->v[1]);

        const unsigned int i2 =
            static_cast<unsigned int>(triangle->v[2]);

        // Filled triangle: one triangle = three indices.
        filledIndices.insert(
            filledIndices.end(),
            { i0, i1, i2 });

        // Wireframe triangle: three edges = six indices.
        wireIndices.insert(
            wireIndices.end(),
            { i0, i1, i1, i2, i2, i0 });
    }

    // 3. Upload vertex positions.
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_triangleVertexBuffer);

    gl->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexData.size() * sizeof(float)),
        vertexData.empty() ? nullptr : vertexData.data(),
        GL_STATIC_DRAW);

    // 4. Upload filled-triangle indices.
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        m_triangleFilledEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            filledIndices.size() * sizeof(unsigned int)),
        filledIndices.empty() ? nullptr : filledIndices.data(),
        GL_STATIC_DRAW);

    // 5. Upload wireframe indices.
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        m_triangleWireEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            wireIndices.size() * sizeof(unsigned int)),
        wireIndices.empty() ? nullptr : wireIndices.data(),
        GL_STATIC_DRAW);

    const GLenum error = gl->glGetError();

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (error != GL_NO_ERROR)
        return false;

    // 6. Save index counts for drawing.
    m_triangleFilledIndexCount =
        static_cast<GLsizei>(filledIndices.size());

    m_triangleWireIndexCount =
        static_cast<GLsizei>(wireIndices.size());

    // Buffers are now up to date.
    m_triangleBuffersDirty = false;

    return true;
}

void Gl3DReps::DrawTriangles()
{
    if (!m_initialized || !m_viewData)
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    // Update buffers only when the triangle data has changed.
    if (m_triangleBuffersDirty)
    {
        if (!UpdateTriangleBuffers())
            return;
    }

    if (m_triangleVertexBuffer == 0)
        return;

    const bool wireframe = m_WireFrameMode;

    const GLsizei indexCount = wireframe
        ? m_triangleWireIndexCount
        : m_triangleFilledIndexCount;

    const GLuint indexBuffer = wireframe
        ? m_triangleWireEBO
        : m_triangleFilledEBO;

    if (indexCount == 0 || indexBuffer == 0)
        return;

    // Bind cached vertex positions.
    gl->glBindBuffer(
        GL_ARRAY_BUFFER,
        m_triangleVertexBuffer);

    gl->glEnableVertexAttribArray(0);

    gl->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr);

    // Bind the index buffer for the selected rendering mode.
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER,
        indexBuffer);

    gl->glDrawElements(
        wireframe ? GL_LINES : GL_TRIANGLES,
        indexCount,
        GL_UNSIGNED_INT,
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

//************************************************************************************************************************************

void Gl3DReps::MarkTetraBuffersDirty()
{
    m_tetraBuffersDirty = true;
}

bool Gl3DReps::UpdateTetraBuffers()
{
    if (!m_viewData)
        return false;

    QOpenGLContext* context = QOpenGLContext::currentContext();
    if (!context)
        return false;

    Geometry* geometry = m_viewData->GetGeometry();
    if (!geometry)
        return false;

    QOpenGLFunctions* gl = context->functions();

    if (m_tetraVertexBuffer == 0)
        gl->glGenBuffers(1, &m_tetraVertexBuffer);

    if (m_tetraVertexBuffer == 0)
        return false;

    std::vector<float> vertexData;
    std::vector<unsigned int> filledIndices;
    std::vector<unsigned int> wireIndices;

    const size_t vertexCount = geometry->Vertices.size();

    vertexData.reserve(vertexCount * 3);

    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
        {
            vertexData.insert(
                vertexData.end(), { 0.0f, 0.0f, 0.0f });
            continue;
        }

        vertexData.push_back(static_cast<float>(vertex->x));
        vertexData.push_back(static_cast<float>(vertex->y));
        vertexData.push_back(static_cast<float>(vertex->z));
    }

    filledIndices.reserve(geometry->Tetras.size() * 12);
    wireIndices.reserve(geometry->Tetras.size() * 12);

    for (const Tetra* tetra : geometry->Tetras)
    {
        if (!tetra)
            continue;

        bool validTetra = true;

        for (int i = 0; i < 4; ++i)
        {
            const auto index = tetra->v[i];

            if (index < 0 ||
                static_cast<size_t>(index) >= vertexCount ||
                geometry->Vertices[static_cast<size_t>(index)] == nullptr)
            {
                validTetra = false;
                break;
            }
        }

        if (!validTetra)
            continue;

        const unsigned int i0 =
            static_cast<unsigned int>(tetra->v[0]);
        const unsigned int i1 =
            static_cast<unsigned int>(tetra->v[1]);
        const unsigned int i2 =
            static_cast<unsigned int>(tetra->v[2]);
        const unsigned int i3 =
            static_cast<unsigned int>(tetra->v[3]);

        // Four triangular faces: 12 indices
        filledIndices.insert(filledIndices.end(),
            {
                i0, i1, i2,
                i0, i3, i1,
                i1, i3, i2,
                i0, i2, i3
            });

        // Six unique edges: 12 indices
        wireIndices.insert(wireIndices.end(),
            {
                i0, i1,
                i1, i2,
                i2, i0,
                i0, i3,
                i1, i3,
                i2, i3
            });
    }

    if (m_tetraFilledEBO == 0)
        gl->glGenBuffers(1, &m_tetraFilledEBO);

    if (m_tetraWireEBO == 0)
        gl->glGenBuffers(1, &m_tetraWireEBO);

    if (m_tetraFilledEBO == 0 || m_tetraWireEBO == 0)
        return false;

    gl->glBindBuffer(GL_ARRAY_BUFFER, m_tetraVertexBuffer);
    gl->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexData.size() * sizeof(float)),
        vertexData.empty() ? nullptr : vertexData.data(),
        GL_STATIC_DRAW);

    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_tetraFilledEBO);
    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            filledIndices.size() * sizeof(unsigned int)),
        filledIndices.empty() ? nullptr : filledIndices.data(),
        GL_STATIC_DRAW);

    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_tetraWireEBO);
    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            wireIndices.size() * sizeof(unsigned int)),
        wireIndices.empty() ? nullptr : wireIndices.data(),
        GL_STATIC_DRAW);

    const GLenum error = gl->glGetError();

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (error != GL_NO_ERROR)
        return false;

    m_tetraFilledIndexCount = filledIndices.size();
    m_tetraWireIndexCount = wireIndices.size();

    m_tetraBuffersDirty = false;

    return true;
}

void Gl3DReps::DrawTetras()
{
    if (!m_initialized || !m_viewData)
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    if (m_tetraBuffersDirty)
    {
        if (!UpdateTetraBuffers())
            return;
    }

    if (m_tetraVertexBuffer == 0)
        return;

    const size_t indexCount =
        m_WireFrameMode
        ? m_tetraWireIndexCount
        : m_tetraFilledIndexCount;

    if (indexCount == 0)
        return;

    const unsigned int indexBuffer =
        m_WireFrameMode
        ? m_tetraWireEBO
        : m_tetraFilledEBO;

    if (indexBuffer == 0)
        return;

    gl->glBindBuffer(GL_ARRAY_BUFFER, m_tetraVertexBuffer);

    gl->glEnableVertexAttribArray(0);

    gl->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);

    gl->glDrawElements(
        m_WireFrameMode ? GL_LINES : GL_TRIANGLES,
        static_cast<GLsizei>(indexCount),
        GL_UNSIGNED_INT,
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

//************************************************************************************************************************************

void Gl3DReps::MarkPentaBuffersDirty()
{
	m_pentaBuffersDirty = true;
}

bool Gl3DReps::UpdatePentaBuffers()
{
    if (!m_viewData)
        return false;

    QOpenGLContext* context = QOpenGLContext::currentContext();
    if (!context)
        return false;

    Geometry* geometry = m_viewData->GetGeometry();
    if (!geometry)
        return false;

    QOpenGLFunctions* gl = context->functions();

    if (m_pentaVertexBuffer == 0)
        gl->glGenBuffers(1, &m_pentaVertexBuffer);

    if (m_pentaVertexBuffer == 0)
        return false;

    std::vector<float> vertexData;
    std::vector<unsigned int> filledIndices;
    std::vector<unsigned int> wireIndices;

    const size_t vertexCount = geometry->Vertices.size();

    vertexData.reserve(vertexCount * 3);

    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
        {
            vertexData.insert(
                vertexData.end(), { 0.0f, 0.0f, 0.0f });
            continue;
        }

        vertexData.push_back(static_cast<float>(vertex->x));
        vertexData.push_back(static_cast<float>(vertex->y));
        vertexData.push_back(static_cast<float>(vertex->z));
    }

    // 8 triangles * 3 indices = 24 indices per penta
    filledIndices.reserve(geometry->Pentas.size() * 24);

    // 9 unique edges * 2 indices = 18 indices per penta
    wireIndices.reserve(geometry->Pentas.size() * 18);

    for (const Penta* penta : geometry->Pentas)
    {
        if (!penta)
            continue;

        bool validPenta = true;

        for (int i = 0; i < 6; ++i)
        {
            const auto index = penta->v[i];

            if (index < 0 ||
                static_cast<size_t>(index) >= vertexCount ||
                geometry->Vertices[static_cast<size_t>(index)] == nullptr)
            {
                validPenta = false;
                break;
            }
        }

        if (!validPenta)
            continue;

        const unsigned int i0 = static_cast<unsigned int>(penta->v[0]);
        const unsigned int i1 = static_cast<unsigned int>(penta->v[1]);
        const unsigned int i2 = static_cast<unsigned int>(penta->v[2]);
        const unsigned int i3 = static_cast<unsigned int>(penta->v[3]);
        const unsigned int i4 = static_cast<unsigned int>(penta->v[4]);
        const unsigned int i5 = static_cast<unsigned int>(penta->v[5]);

        // Bottom triangular face
        filledIndices.insert(filledIndices.end(),
            {
                i0, i2, i1
            });

        // Top triangular face
        filledIndices.insert(filledIndices.end(),
            {
                i3, i4, i5
            });

        // Quadrilateral face 0-1-4-3
        filledIndices.insert(filledIndices.end(),
            {
                i0, i1, i4,
                i0, i4, i3
            });

        // Quadrilateral face 1-2-5-4
        filledIndices.insert(filledIndices.end(),
            {
                i1, i2, i5,
                i1, i5, i4
            });

        // Quadrilateral face 2-0-3-5
        filledIndices.insert(filledIndices.end(),
            {
                i2, i0, i3,
                i2, i3, i5
            });

        // Nine unique edges
        wireIndices.insert(wireIndices.end(),
            {
                i0, i1,
                i1, i2,
                i2, i0,

                i3, i4,
                i4, i5,
                i5, i3,

                i0, i3,
                i1, i4,
                i2, i5
            });
    }

    if (m_pentaFilledEBO == 0)
        gl->glGenBuffers(1, &m_pentaFilledEBO);

    if (m_pentaWireEBO == 0)
        gl->glGenBuffers(1, &m_pentaWireEBO);

    if (m_pentaFilledEBO == 0 || m_pentaWireEBO == 0)
        return false;

    // Upload vertex coordinates
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_pentaVertexBuffer);

    gl->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexData.size() * sizeof(float)),
        vertexData.empty() ? nullptr : vertexData.data(),
        GL_STATIC_DRAW);

    // Upload filled-face indices
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_pentaFilledEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            filledIndices.size() * sizeof(unsigned int)),
        filledIndices.empty() ? nullptr : filledIndices.data(),
        GL_STATIC_DRAW);

    // Upload wireframe indices
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_pentaWireEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            wireIndices.size() * sizeof(unsigned int)),
        wireIndices.empty() ? nullptr : wireIndices.data(),
        GL_STATIC_DRAW);

    const GLenum error = gl->glGetError();

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (error != GL_NO_ERROR)
        return false;

    m_pentaFilledIndexCount = filledIndices.size();
    m_pentaWireIndexCount = wireIndices.size();

    m_pentaBuffersDirty = false;

    return true;
}

void Gl3DReps::DrawPentas()
{
    if (!m_initialized || !m_viewData)
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    if (m_pentaBuffersDirty)
    {
        if (!UpdatePentaBuffers())
            return;
    }

    if (m_pentaVertexBuffer == 0)
        return;

    const size_t indexCount =
        m_WireFrameMode
        ? m_pentaWireIndexCount
        : m_pentaFilledIndexCount;

    if (indexCount == 0)
        return;

    const unsigned int indexBuffer =
        m_WireFrameMode
        ? m_pentaWireEBO
        : m_pentaFilledEBO;

    if (indexBuffer == 0)
        return;

    gl->glBindBuffer(GL_ARRAY_BUFFER, m_pentaVertexBuffer);

    gl->glEnableVertexAttribArray(0);

    gl->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);

    gl->glDrawElements(
        m_WireFrameMode ? GL_LINES : GL_TRIANGLES,
        static_cast<GLsizei>(indexCount),
        GL_UNSIGNED_INT,
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

//************************************************************************************************************************************

void Gl3DReps::MarkHexaBuffersDirty()
{
	m_hexaBuffersDirty = true;
}

bool Gl3DReps::UpdateHexaBuffers()
{
    if (!m_viewData)
        return false;

    QOpenGLContext* context = QOpenGLContext::currentContext();
    if (!context)
        return false;

    Geometry* geometry = m_viewData->GetGeometry();
    if (!geometry)
        return false;

    QOpenGLFunctions* gl = context->functions();

    if (m_hexaVertexBuffer == 0)
        gl->glGenBuffers(1, &m_hexaVertexBuffer);

    if (m_hexaVertexBuffer == 0)
        return false;

    std::vector<float> vertexData;
    std::vector<unsigned int> filledIndices;
    std::vector<unsigned int> wireIndices;

    const size_t vertexCount = geometry->Vertices.size();

    vertexData.reserve(vertexCount * 3);

    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
        {
            vertexData.insert(
                vertexData.end(), { 0.0f, 0.0f, 0.0f });
            continue;
        }

        vertexData.push_back(static_cast<float>(vertex->x));
        vertexData.push_back(static_cast<float>(vertex->y));
        vertexData.push_back(static_cast<float>(vertex->z));
    }

    // 6 faces * 2 triangles * 3 indices = 36 indices per hexa
    filledIndices.reserve(geometry->Hexas.size() * 36);

    // 12 unique edges * 2 indices = 24 indices per hexa
    wireIndices.reserve(geometry->Hexas.size() * 24);

    for (const Hexa* hexa : geometry->Hexas)
    {
        if (!hexa)
            continue;

        bool validHexa = true;

        for (int i = 0; i < 8; ++i)
        {
            const auto index = hexa->v[i];

            if (index < 0 ||
                static_cast<size_t>(index) >= vertexCount ||
                geometry->Vertices[static_cast<size_t>(index)] == nullptr)
            {
                validHexa = false;
                break;
            }
        }

        if (!validHexa)
            continue;

        const unsigned int i0 = static_cast<unsigned int>(hexa->v[0]);
        const unsigned int i1 = static_cast<unsigned int>(hexa->v[1]);
        const unsigned int i2 = static_cast<unsigned int>(hexa->v[2]);
        const unsigned int i3 = static_cast<unsigned int>(hexa->v[3]);
        const unsigned int i4 = static_cast<unsigned int>(hexa->v[4]);
        const unsigned int i5 = static_cast<unsigned int>(hexa->v[5]);
        const unsigned int i6 = static_cast<unsigned int>(hexa->v[6]);
        const unsigned int i7 = static_cast<unsigned int>(hexa->v[7]);

        // Bottom face: 0, 1, 2, 3
        filledIndices.insert(filledIndices.end(),
            {
                i0, i2, i1,
                i0, i3, i2
            });

        // Top face: 4, 5, 6, 7
        filledIndices.insert(filledIndices.end(),
            {
                i4, i5, i6,
                i4, i6, i7
            });

        // Front face: 0, 1, 5, 4
        filledIndices.insert(filledIndices.end(),
            {
                i0, i1, i5,
                i0, i5, i4
            });

        // Right face: 1, 2, 6, 5
        filledIndices.insert(filledIndices.end(),
            {
                i1, i2, i6,
                i1, i6, i5
            });

        // Back face: 2, 3, 7, 6
        filledIndices.insert(filledIndices.end(),
            {
                i2, i3, i7,
                i2, i7, i6
            });

        // Left face: 3, 0, 4, 7
        filledIndices.insert(filledIndices.end(),
            {
                i3, i0, i4,
                i3, i4, i7
            });

        // 12 unique edges
        wireIndices.insert(wireIndices.end(),
            {
                i0, i1,
                i1, i2,
                i2, i3,
                i3, i0,

                i4, i5,
                i5, i6,
                i6, i7,
                i7, i4,

                i0, i4,
                i1, i5,
                i2, i6,
                i3, i7
            });
    }

    if (m_hexaFilledEBO == 0)
        gl->glGenBuffers(1, &m_hexaFilledEBO);

    if (m_hexaWireEBO == 0)
        gl->glGenBuffers(1, &m_hexaWireEBO);

    if (m_hexaFilledEBO == 0 || m_hexaWireEBO == 0)
        return false;

    // Upload vertex coordinates
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_hexaVertexBuffer);

    gl->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexData.size() * sizeof(float)),
        vertexData.empty() ? nullptr : vertexData.data(),
        GL_STATIC_DRAW);

    // Upload filled-face indices
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_hexaFilledEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            filledIndices.size() * sizeof(unsigned int)),
        filledIndices.empty() ? nullptr : filledIndices.data(),
        GL_STATIC_DRAW);

    // Upload wireframe indices
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_hexaWireEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            wireIndices.size() * sizeof(unsigned int)),
        wireIndices.empty() ? nullptr : wireIndices.data(),
        GL_STATIC_DRAW);

    const GLenum error = gl->glGetError();

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (error != GL_NO_ERROR)
        return false;

    m_hexaFilledIndexCount = filledIndices.size();
    m_hexaWireIndexCount = wireIndices.size();

    m_hexaBuffersDirty = false;

    return true;
}

void Gl3DReps::DrawHexas()
{
    if (!m_initialized || !m_viewData)
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    if (m_hexaBuffersDirty)
    {
        if (!UpdateHexaBuffers())
            return;
    }

    if (m_hexaVertexBuffer == 0)
        return;

    const size_t indexCount =
        m_WireFrameMode
        ? m_hexaWireIndexCount
        : m_hexaFilledIndexCount;

    if (indexCount == 0)
        return;

    const unsigned int indexBuffer =
        m_WireFrameMode
        ? m_hexaWireEBO
        : m_hexaFilledEBO;

    if (indexBuffer == 0)
        return;

    gl->glBindBuffer(GL_ARRAY_BUFFER, m_hexaVertexBuffer);

    gl->glEnableVertexAttribArray(0);

    gl->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);

    gl->glDrawElements(
        m_WireFrameMode ? GL_LINES : GL_TRIANGLES,
        static_cast<GLsizei>(indexCount),
        GL_UNSIGNED_INT,
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

//************************************************************************************************************************************

void Gl3DReps::MarkPyramidBuffersDirty()
{
	m_pyramidBuffersDirty = true;
}

bool Gl3DReps::UpdatePyramidBuffers()
{
    if (!m_viewData)
        return false;

    QOpenGLContext* context = QOpenGLContext::currentContext();
    if (!context)
        return false;

    Geometry* geometry = m_viewData->GetGeometry();
    if (!geometry)
        return false;

    QOpenGLFunctions* gl = context->functions();

    if (m_pyramidVertexBuffer == 0)
        gl->glGenBuffers(1, &m_pyramidVertexBuffer);

    if (m_pyramidVertexBuffer == 0)
        return false;

    std::vector<float> vertexData;
    std::vector<unsigned int> filledIndices;
    std::vector<unsigned int> wireIndices;

    const size_t vertexCount = geometry->Vertices.size();

    vertexData.reserve(vertexCount * 3);

    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
        {
            vertexData.insert(
                vertexData.end(), { 0.0f, 0.0f, 0.0f });
            continue;
        }

        vertexData.push_back(static_cast<float>(vertex->x));
        vertexData.push_back(static_cast<float>(vertex->y));
        vertexData.push_back(static_cast<float>(vertex->z));
    }

    // 6 triangles * 3 indices = 18 indices per pyramid
    filledIndices.reserve(geometry->Pyramids.size() * 18);

    // 8 unique edges * 2 indices = 16 indices per pyramid
    wireIndices.reserve(geometry->Pyramids.size() * 16);

    for (const Pyramid* pyramid : geometry->Pyramids)
    {
        if (!pyramid)
            continue;

        bool validPyramid = true;

        for (int i = 0; i < 5; ++i)
        {
            const auto index = pyramid->v[i];

            if (index < 0 ||
                static_cast<size_t>(index) >= vertexCount ||
                geometry->Vertices[static_cast<size_t>(index)] == nullptr)
            {
                validPyramid = false;
                break;
            }
        }

        if (!validPyramid)
            continue;

        const unsigned int i0 = static_cast<unsigned int>(pyramid->v[0]);
        const unsigned int i1 = static_cast<unsigned int>(pyramid->v[1]);
        const unsigned int i2 = static_cast<unsigned int>(pyramid->v[2]);
        const unsigned int i3 = static_cast<unsigned int>(pyramid->v[3]);
        const unsigned int i4 = static_cast<unsigned int>(pyramid->v[4]);

        // Base quad: two triangles
        filledIndices.insert(filledIndices.end(),
            {
                i0, i2, i1,
                i0, i3, i2
            });

        // Four triangular side faces
        filledIndices.insert(filledIndices.end(),
            {
                i0, i1, i4,
                i1, i2, i4,
                i2, i3, i4,
                i3, i0, i4
            });

        // Four base edges + four apex edges
        wireIndices.insert(wireIndices.end(),
            {
                i0, i1,
                i1, i2,
                i2, i3,
                i3, i0,

                i0, i4,
                i1, i4,
                i2, i4,
                i3, i4
            });
    }

    if (m_pyramidFilledEBO == 0)
        gl->glGenBuffers(1, &m_pyramidFilledEBO);

    if (m_pyramidWireEBO == 0)
        gl->glGenBuffers(1, &m_pyramidWireEBO);

    if (m_pyramidFilledEBO == 0 || m_pyramidWireEBO == 0)
        return false;

    // Upload vertex coordinates
    gl->glBindBuffer(GL_ARRAY_BUFFER, m_pyramidVertexBuffer);

    gl->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            vertexData.size() * sizeof(float)),
        vertexData.empty() ? nullptr : vertexData.data(),
        GL_STATIC_DRAW);

    // Upload filled indices
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_pyramidFilledEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            filledIndices.size() * sizeof(unsigned int)),
        filledIndices.empty() ? nullptr : filledIndices.data(),
        GL_STATIC_DRAW);

    // Upload wireframe indices
    gl->glBindBuffer(
        GL_ELEMENT_ARRAY_BUFFER, m_pyramidWireEBO);

    gl->glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(
            wireIndices.size() * sizeof(unsigned int)),
        wireIndices.empty() ? nullptr : wireIndices.data(),
        GL_STATIC_DRAW);

    const GLenum error = gl->glGetError();

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (error != GL_NO_ERROR)
        return false;

    m_pyramidFilledIndexCount = filledIndices.size();
    m_pyramidWireIndexCount = wireIndices.size();

    m_pyramidBuffersDirty = false;

    return true;
}

void Gl3DReps::DrawPyramids()
{
    if (!m_initialized || !m_viewData)
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* gl = context->functions();

    if (m_pyramidBuffersDirty)
    {
        if (!UpdatePyramidBuffers())
            return;
    }

    if (m_pyramidVertexBuffer == 0)
        return;

    const size_t indexCount =
        m_WireFrameMode
        ? m_pyramidWireIndexCount
        : m_pyramidFilledIndexCount;

    if (indexCount == 0)
        return;

    const unsigned int indexBuffer =
        m_WireFrameMode
        ? m_pyramidWireEBO
        : m_pyramidFilledEBO;

    if (indexBuffer == 0)
        return;

    gl->glBindBuffer(GL_ARRAY_BUFFER, m_pyramidVertexBuffer);

    gl->glEnableVertexAttribArray(0);

    gl->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);

    gl->glDrawElements(
        m_WireFrameMode ? GL_LINES : GL_TRIANGLES,
        static_cast<GLsizei>(indexCount),
        GL_UNSIGNED_INT,
        nullptr);

    gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

//************************************************************************************************************************************

