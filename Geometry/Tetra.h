#pragma once
#include "GeometryDLLExport.h"
class GEOMETRY_API Tetra
{
public:
	Tetra();
	~Tetra();

	long m_lID;
	double* v;
	long m_lComponentIndex;
};

