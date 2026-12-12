#include "Tetra.h"


Tetra::Tetra()
{
	m_lID = -1;
	v = nullptr;
	m_lComponentIndex = -1;
}

Tetra::~Tetra()
{
	if (v != nullptr)
	{
		delete[] v;
		v = nullptr;
	}
}