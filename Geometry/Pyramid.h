#pragma once
#include "GeometryDLLExport.h"
class GEOMETRY_API Pyramid
{
public:
	Pyramid();
	~Pyramid();

	long m_lID;
	double* v; 
	long m_lComponentIndex;
};

