#include "Vertex.h"

Vertex::Vertex()
{
	m_lID = -1;
	x = 0.0;
	y = 0.0;
	z = 0.0;
}

Vertex::Vertex(double x, double y, double z)
{ 
	this->x = x;
	this->y = y;
	this->z = z;
	this->m_lID = -1;
}

Vertex::~Vertex()
{

}