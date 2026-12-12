#pragma once
#include "GeometryDLLExport.h"
#include <vector>
class Vertex;
class Triangle;
class Quad;
class Penta;
class Hexa;
class Tetra;
class Pyramid;
class Component;

struct BoundingBox
{
	double minX = 0.0;
	double minY = 0.0;
	double minZ = 0.0;

	double maxX = 0.0;
	double maxY = 0.0;
	double maxZ = 0.0;
};

class GEOMETRY_API Geometry
{

public:
	Geometry();
	~Geometry();

	long m_iGeometryId;
	std::vector<Vertex*> Vertices;
	std::vector<Triangle*> Triangles;
	std::vector<Quad*> Quads;
	std::vector<Penta*> Pentas;
	std::vector<Hexa*> Hexas;
	std::vector<Tetra*> Tetras;
	std::vector<Pyramid*> Pyramids;
	std::vector<Component*> Components;

	void AddVertex(Vertex* vertex);
	void AddTriangle(Triangle* triangle);
	void AddQuad(Quad* quad);
	void AddPenta(Penta* penta);
	void AddHexa(Hexa* hexa);
	void AddTetra(Tetra* tetra);
	void AddPyramid(Pyramid* pyramid);
	void AddComponent(Component* component);

	bool ComputeBoundingBox(BoundingBox& bounds);

	BoundingBox m_boundingBox;
	bool m_bGeometryChanged;
};

