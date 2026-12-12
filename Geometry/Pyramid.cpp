#include "Pyramid.h"

Pyramid::Pyramid() : m_lID(-1)
{
	v = nullptr;
	m_lComponentIndex = -1;
}

Pyramid::~Pyramid()
{
	if (v != nullptr)
	{
		delete[] v;
		v = nullptr;
	}
}