#include "Triangle.h"


Triangle::Triangle()
{
	m_lID = -1;
	v = nullptr;
	m_lComponentIndex = -1;
}

Triangle::~Triangle()
{
	if (v)
	{
		delete[] v;
		v = nullptr;
	}
}
