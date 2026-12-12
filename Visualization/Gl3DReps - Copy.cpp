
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

Gl3DReps::~Gl3DReps()
{
    // Call cleanup() while the OpenGL context is current.
}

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

void Gl3DReps::cleanup()
{
    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    if (m_vertexBuffer != 0)
    {
        context->functions()->glDeleteBuffers(
            1,
            &m_vertexBuffer
        );

        m_vertexBuffer = 0;
    }

    m_initialized = false;
}

void Gl3DReps::SetViewData(ViewData* viewData)
{
    m_viewData = viewData;
}

void Gl3DReps::DrawNodes()
{
    if (!m_initialized || !m_viewData)
        return;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry || geometry->Vertices.empty())
        return;

    // Convert the imported double coordinates to GPU floats.
    std::vector<float> vertices;
    vertices.reserve(geometry->Vertices.size() * 3);

    for (const Vertex* vertex : geometry->Vertices)
    {
        if (!vertex)
            continue;

        vertices.push_back(static_cast<float>(vertex->x));
        vertices.push_back(static_cast<float>(vertex->y));
        vertices.push_back(static_cast<float>(vertex->z));
    }

    if (vertices.empty())
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* functions = context->functions();

    // Upload node positions.
    functions->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    functions->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    // Each vertex contains three floats: X, Y, Z.
    functions->glEnableVertexAttribArray(0);

    functions->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    // Draw one point per imported node.
    functions->glDrawArrays(
        GL_POINTS,
        0,
        static_cast<GLsizei>(vertices.size() / 3)
    );

    functions->glDisableVertexAttribArray(0);
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Gl3DReps::DrawQuads()
{
    if (!m_initialized || !m_viewData)
        return;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry ||
        geometry->Vertices.empty() ||
        geometry->Quads.empty())
    {
        return;
    }

    std::vector<float> vertices;

    if (m_WireFrameMode)
        vertices.reserve(geometry->Quads.size() * 8 * 3);
    else
        vertices.reserve(geometry->Quads.size() * 6 * 3);

    for (const Quad* quad : geometry->Quads)
    {
        if (!quad || !quad->v)
            continue;

        // Four vertex indices belonging to this quad.
        const size_t i0 = static_cast<size_t>(quad->v[0]);
        const size_t i1 = static_cast<size_t>(quad->v[1]);
        const size_t i2 = static_cast<size_t>(quad->v[2]);
        const size_t i3 = static_cast<size_t>(quad->v[3]);

        // Select the vertex order based on the drawing mode.
        const size_t indices[] =
        {
            i0, i1, i2, i3
        };

        bool validQuad = true;

        for (const size_t index : indices)
        {
            if (index >= geometry->Vertices.size() ||
                !geometry->Vertices[index])
            {
                validQuad = false;
                break;
            }
        }

        if (!validQuad)
            continue;

        if (m_WireFrameMode)
        {
            // Draw the four boundary edges of the quad.
            const size_t edges[] =
            {
                i0, i1,
                i1, i2,
                i2, i3,
                i3, i0
            };

            for (const size_t index : edges)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
        else
        {
            // Split the quad into two triangles.
            const size_t triangles[] =
            {
                i0, i1, i2,
                i0, i2, i3
            };

            for (const size_t index : triangles)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
    }

    if (vertices.empty())
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* functions = context->functions();

    functions->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    functions->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    functions->glEnableVertexAttribArray(0);

    functions->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    if (m_WireFrameMode)
    {
        functions->glDrawArrays(
            GL_LINES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }
    else
    {
        functions->glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }

    functions->glDisableVertexAttribArray(0);
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Gl3DReps::DrawTriangles()
{
    if (!m_initialized || !m_viewData)
        return;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry ||
        geometry->Vertices.empty() ||
        geometry->Triangles.empty())
    {
        return;
    }

    std::vector<float> vertices;

    if (m_WireFrameMode)
        vertices.reserve(geometry->Triangles.size() * 6 * 3);
    else
        vertices.reserve(geometry->Triangles.size() * 3 * 3);

    for (const Triangle* triangle : geometry->Triangles)
    {
        if (!triangle || !triangle->v)
            continue;

        // Three vertex indices belonging to this triangle.
        const size_t i0 = static_cast<size_t>(triangle->v[0]);
        const size_t i1 = static_cast<size_t>(triangle->v[1]);
        const size_t i2 = static_cast<size_t>(triangle->v[2]);

        const size_t indices[] = { i0, i1, i2 };

        bool validTriangle = true;

        for (const size_t index : indices)
        {
            if (index >= geometry->Vertices.size() ||
                !geometry->Vertices[index])
            {
                validTriangle = false;
                break;
            }
        }

        if (!validTriangle)
            continue;

        if (m_WireFrameMode)
        {
            // Draw the three boundary edges.
            const size_t edges[] =
            {
                i0, i1,
                i1, i2,
                i2, i0
            };

            for (const size_t index : edges)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
        else
        {
            // Draw the filled triangle.
            for (const size_t index : indices)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
    }

    if (vertices.empty())
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* functions = context->functions();

    functions->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    functions->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    functions->glEnableVertexAttribArray(0);

    functions->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    if (m_WireFrameMode)
    {
        functions->glDrawArrays(
            GL_LINES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }
    else
    {
        functions->glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }

    functions->glDisableVertexAttribArray(0);
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Gl3DReps::DrawTetras()
{
    if (!m_initialized || !m_viewData)
        return;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry ||
        geometry->Vertices.empty() ||
        geometry->Tetras.empty())
    {
        return;
    }

    std::vector<float> vertices;

    // 6 edges for wireframe; 4 triangular faces = 12 vertices for filled mode.
    if (m_WireFrameMode)
        vertices.reserve(geometry->Tetras.size() * 6 * 2 * 3);
    else
        vertices.reserve(geometry->Tetras.size() * 4 * 3 * 3);

    for (const Tetra* tetra : geometry->Tetras)
    {
        if (!tetra || !tetra->v)
            continue;

        // Four vertex indices belonging to this tetrahedron.
        const size_t i0 = static_cast<size_t>(tetra->v[0]);
        const size_t i1 = static_cast<size_t>(tetra->v[1]);
        const size_t i2 = static_cast<size_t>(tetra->v[2]);
        const size_t i3 = static_cast<size_t>(tetra->v[3]);

        const size_t indices[] = { i0, i1, i2, i3 };

        bool validTetra = true;

        for (const size_t index : indices)
        {
            if (index >= geometry->Vertices.size() ||
                !geometry->Vertices[index])
            {
                validTetra = false;
                break;
            }
        }

        if (!validTetra)
            continue;

        if (m_WireFrameMode)
        {
            // Six edges of a tetrahedron.
            const size_t edges[] =
            {
                i0, i1,
                i1, i2,
                i2, i0,
                i0, i3,
                i1, i3,
                i2, i3
            };

            for (const size_t index : edges)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
        else
        {
            // Four triangular faces, each represented by three vertices.
            const size_t triangles[] =
            {
                i0, i1, i2,
                i0, i3, i1,
                i1, i3, i2,
                i2, i3, i0
            };

            for (const size_t index : triangles)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
    }

    if (vertices.empty())
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* functions = context->functions();

    functions->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    functions->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    functions->glEnableVertexAttribArray(0);

    functions->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    if (m_WireFrameMode)
    {
        functions->glDrawArrays(
            GL_LINES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }
    else
    {
        functions->glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }

    functions->glDisableVertexAttribArray(0);
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Gl3DReps::DrawPentas()
{
    if (!m_initialized || !m_viewData)
        return;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry ||
        geometry->Vertices.empty() ||
        geometry->Pentas.empty())
    {
        return;
    }

    std::vector<float> vertices;

    // 8 edges for wireframe; 6 triangles for filled surfaces.
    if (m_WireFrameMode)
        vertices.reserve(geometry->Pentas.size() * 8 * 2 * 3);
    else
        vertices.reserve(geometry->Pentas.size() * 6 * 3 * 3);

    for (const Penta* penta : geometry->Pentas)
    {
        if (!penta || !penta->v)
            continue;

        // Five vertex indices.
        const size_t i0 = static_cast<size_t>(penta->v[0]);
        const size_t i1 = static_cast<size_t>(penta->v[1]);
        const size_t i2 = static_cast<size_t>(penta->v[2]);
        const size_t i3 = static_cast<size_t>(penta->v[3]);
        const size_t i4 = static_cast<size_t>(penta->v[4]);

        const size_t indices[] = { i0, i1, i2, i3, i4 };

        bool validPenta = true;

        for (const size_t index : indices)
        {
            if (index >= geometry->Vertices.size() ||
                !geometry->Vertices[index])
            {
                validPenta = false;
                break;
            }
        }

        if (!validPenta)
            continue;

        if (m_WireFrameMode)
        {
            // Eight edges of a 5-node pyramid.
            const size_t edges[] =
            {
                i0, i1,
                i1, i2,
                i2, i3,
                i3, i0,
                i0, i4,
                i1, i4,
                i2, i4,
                i3, i4
            };

            for (const size_t index : edges)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
        else
        {
            // Four triangular sides plus a quadrilateral base.
            const size_t triangles[] =
            {
                // Base (two triangles).
                i0, i1, i2,
                i0, i2, i3,

                // Four triangular sides.
                i0, i1, i4,
                i1, i2, i4,
                i2, i3, i4,
                i3, i0, i4
            };

            for (const size_t index : triangles)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
    }

    if (vertices.empty())
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* functions = context->functions();

    functions->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    functions->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    functions->glEnableVertexAttribArray(0);

    functions->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    if (m_WireFrameMode)
    {
        functions->glDrawArrays(
            GL_LINES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }
    else
    {
        functions->glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }

    functions->glDisableVertexAttribArray(0);
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Gl3DReps::DrawHexas()
{
    if (!m_initialized || !m_viewData)
        return;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry || geometry->Vertices.empty() || geometry->Hexas.empty())
        return;

    std::vector<float> vertices;

    if (m_WireFrameMode)
        vertices.reserve(geometry->Hexas.size() * 12 * 2 * 3);
    else
        vertices.reserve(geometry->Hexas.size() * 12 * 3);

    for (const Hexa* hexa : geometry->Hexas)
    {
        if (!hexa || !hexa->v)
            continue;

        const size_t i0 = static_cast<size_t>(hexa->v[0]);
        const size_t i1 = static_cast<size_t>(hexa->v[1]);
        const size_t i2 = static_cast<size_t>(hexa->v[2]);
        const size_t i3 = static_cast<size_t>(hexa->v[3]);
        const size_t i4 = static_cast<size_t>(hexa->v[4]);
        const size_t i5 = static_cast<size_t>(hexa->v[5]);
        const size_t i6 = static_cast<size_t>(hexa->v[6]);
        const size_t i7 = static_cast<size_t>(hexa->v[7]);

        const size_t indices[] =
        {
            i0, i1, i2, i3, i4, i5, i6, i7
        };

        bool validHexa = true;

        for (const size_t index : indices)
        {
            if (index >= geometry->Vertices.size() ||
                !geometry->Vertices[index])
            {
                validHexa = false;
                break;
            }
        }

        if (!validHexa)
            continue;

        if (m_WireFrameMode)
        {
            // 12 edges of the hexahedron
            const size_t edges[] =
            {
                i0, i1, i1, i2, i2, i3, i3, i0,
                i4, i5, i5, i6, i6, i7, i7, i4,
                i0, i4, i1, i5, i2, i6, i3, i7
            };

            for (const size_t index : edges)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
        else
        {
            // Six quadrilateral faces, each split into two triangles
            const size_t triangles[] =
            {
                // Bottom face
                i0, i1, i2, i0, i2, i3,

                // Top face
                i4, i6, i5, i4, i7, i6,

                // Front face
                i0, i4, i5, i0, i5, i1,

                // Right face
                i1, i5, i6, i1, i6, i2,

                // Back face
                i2, i6, i7, i2, i7, i3,

                // Left face
                i3, i7, i4, i3, i4, i0
            };

            for (const size_t index : triangles)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
    }

    if (vertices.empty())
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* functions = context->functions();

    functions->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    functions->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    functions->glEnableVertexAttribArray(0);

    functions->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    if (m_WireFrameMode)
    {
        functions->glDrawArrays(
            GL_LINES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }
    else
    {
        functions->glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }

    functions->glDisableVertexAttribArray(0);
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Gl3DReps::DrawPyramids()
{
    if (!m_initialized || !m_viewData)
        return;

    Geometry* geometry = m_viewData->GetGeometry();

    if (!geometry || geometry->Vertices.empty() ||
        geometry->Pyramids.empty())
        return;

    std::vector<float> vertices;

    if (m_WireFrameMode)
        vertices.reserve(geometry->Pyramids.size() * 8 * 2 * 3);
    else
        vertices.reserve(geometry->Pyramids.size() * 6 * 3 * 3);

    for (const Pyramid* pyramid : geometry->Pyramids)
    {
        if (!pyramid || !pyramid->v)
            continue;

        const size_t i0 = static_cast<size_t>(pyramid->v[0]);
        const size_t i1 = static_cast<size_t>(pyramid->v[1]);
        const size_t i2 = static_cast<size_t>(pyramid->v[2]);
        const size_t i3 = static_cast<size_t>(pyramid->v[3]);
        const size_t i4 = static_cast<size_t>(pyramid->v[4]);

        const size_t indices[] = { i0, i1, i2, i3, i4 };

        bool validPyramid = true;

        for (const size_t index : indices)
        {
            if (index >= geometry->Vertices.size() ||
                !geometry->Vertices[index])
            {
                validPyramid = false;
                break;
            }
        }

        if (!validPyramid)
            continue;

        if (m_WireFrameMode)
        {
            // 4 base edges + 4 edges connecting the apex to the base
            const size_t edges[] =
            {
                i0, i1,
                i1, i2,
                i2, i3,
                i3, i0,
                i0, i4,
                i1, i4,
                i2, i4,
                i3, i4
            };

            for (const size_t index : edges)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
        else
        {
            // Base quad split into 2 triangles + 4 triangular side faces
            const size_t triangles[] =
            {
                // Base
                i0, i1, i2,
                i0, i2, i3,

                // Side faces
                i0, i1, i4,
                i1, i2, i4,
                i2, i3, i4,
                i3, i0, i4
            };

            for (const size_t index : triangles)
            {
                const Vertex* vertex = geometry->Vertices[index];

                vertices.push_back(static_cast<float>(vertex->x));
                vertices.push_back(static_cast<float>(vertex->y));
                vertices.push_back(static_cast<float>(vertex->z));
            }
        }
    }

    if (vertices.empty())
        return;

    QOpenGLContext* context = QOpenGLContext::currentContext();

    if (!context)
        return;

    QOpenGLFunctions* functions = context->functions();

    functions->glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);

    functions->glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );

    functions->glEnableVertexAttribArray(0);

    functions->glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    if (m_WireFrameMode)
    {
        functions->glDrawArrays(
            GL_LINES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }
    else
    {
        functions->glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(vertices.size() / 3)
        );
    }

    functions->glDisableVertexAttribArray(0);
    functions->glBindBuffer(GL_ARRAY_BUFFER, 0);
}