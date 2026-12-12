#include "Hexa.h"

Hexa::Hexa()
{
	m_lID = -1;
	v = nullptr;
	m_lComponentIndex = -1;
}

Hexa::~Hexa()
{
	if (v != nullptr)
	{
		delete[] v;
		v = nullptr;
	}
}