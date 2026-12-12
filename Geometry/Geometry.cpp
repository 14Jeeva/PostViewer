#include "Geometry.h"
#include "Vertex.h"
#include <limits>
#include <algorithm>
#include <cmath>

Geometry::Geometry()
{
	m_iGeometryId = -1;
	m_bGeometryChanged = false;
}

Geometry::~Geometry()
{
	for (Vertex* pVert : Vertices)
	{
		delete pVert;
	}
	Vertices.clear();

	for (Triangle* pTri : Triangles)
	{
		delete pTri;
	}
	Triangles.clear();

	for (Quad* pQuad : Quads)
	{
		delete pQuad;
	}
	Quads.clear();

	for (Penta* pPenta : Pentas)
	{
		delete pPenta;
	}
	Pentas.clear();

	for (Hexa* pHexa : Hexas)
	{
		delete pHexa;
	}
	Hexas.clear();

	for (Tetra* pTetra : Tetras)
	{
		delete pTetra;
	}
	Tetras.clear();

	for (Pyramid* pPyramid : Pyramids)
	{
		delete pPyramid;
	}
	Pyramids.clear();

	for (Component* pComponent : Components)
	{
		delete pComponent;
	}
	Components.clear();
}

void Geometry::AddVertex(Vertex* vertex)
{
	if (vertex == nullptr)
		return;
	Vertices.push_back(vertex);
}

void Geometry::AddTriangle(Triangle* triangle)
{
	if (triangle == nullptr)
		return;
	Triangles.push_back(triangle);
}
	
void Geometry::AddQuad(Quad* quad)
{
	if (quad == nullptr)
		return;
	Quads.push_back(quad);
}

void Geometry::AddPenta(Penta* penta)
{
	if (penta == nullptr)
		return;
	Pentas.push_back(penta);
}		

void Geometry::AddHexa(Hexa* hexa)
{
	if (hexa == nullptr)
		return;
	Hexas.push_back(hexa);
}

void Geometry::AddTetra(Tetra* tetra)
{
	if (tetra == nullptr)
		return;
	Tetras.push_back(tetra);
}	

void Geometry::AddPyramid(Pyramid* pyramid)
{
	if (pyramid == nullptr)
		return;
	Pyramids.push_back(pyramid);
}

void Geometry::AddComponent(Component* component)
{
	if (component == nullptr)
		return;
	Components.push_back(component);
}

bool Geometry::ComputeBoundingBox(BoundingBox& bounds) 
{
	if (Vertices.empty())
		return false;

	bounds.minX = bounds.minY = bounds.minZ =
		std::numeric_limits<double>::max();

	bounds.maxX = bounds.maxY = bounds.maxZ =
		std::numeric_limits<double>::lowest();

	bool hasValidVertex = false;

	for (const Vertex* vertex : Vertices)
	{
		if (vertex == nullptr)
			continue;

		if (!std::isfinite(vertex->x) ||
			!std::isfinite(vertex->y) ||
			!std::isfinite(vertex->z))
		{
			continue;
		}

		bounds.minX = std::min(bounds.minX, vertex->x);
		bounds.minY = std::min(bounds.minY, vertex->y);
		bounds.minZ = std::min(bounds.minZ, vertex->z);

		bounds.maxX = std::max(bounds.maxX, vertex->x);
		bounds.maxY = std::max(bounds.maxY, vertex->y);
		bounds.maxZ = std::max(bounds.maxZ, vertex->z);

		hasValidVertex = true;
	}

	return hasValidVertex;
}