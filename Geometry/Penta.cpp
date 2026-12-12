#include "Penta.h"

Penta::Penta()
{
	m_lID = -1;
	v = nullptr;
	m_lComponentIndex = -1;
}

Penta::~Penta()
{
	if (v != nullptr)
	{
		delete[] v;
		v = nullptr;
	}
}