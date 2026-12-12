#include "Quad.h"


Quad::Quad() : m_lID(-1)
{
	v = nullptr;
	m_lComponentIndex = -1;
}

Quad::~Quad()
{
	if (v != nullptr)
	{
		delete[] v;
		v = nullptr;
	}
}