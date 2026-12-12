#pragma once
#include "GeometryDLLExport.h"

class GEOMETRY_API Quad
{
public:
	Quad();
	~Quad();

	long m_lID;
	double* v;	
	long m_lComponentIndex;
};

