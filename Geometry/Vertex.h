#pragma once
#include "GeometryDLLExport.h"
class GEOMETRY_API Vertex
{
public:
	Vertex();
	Vertex(double x, double y, double z);
	~Vertex();

	long m_lID;
	double x, y, z;
};

