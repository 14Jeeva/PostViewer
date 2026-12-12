#pragma once
#include "GeometryDLLExport.h"
class GEOMETRY_API Component
{
public:
	Component();
	~Component();
	Component(double x, double y, double z);

	long m_lID;
	double color[4]; // RGBA values
};

