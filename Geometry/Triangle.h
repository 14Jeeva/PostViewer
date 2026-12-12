#pragma once
#include "GeometryDLLExport.h"
class GEOMETRY_API Triangle
{
public:
	Triangle();
	~Triangle();

	long m_lID;
	double* v;
	long m_lComponentIndex;
};

