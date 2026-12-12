#include "Component.h"

Component::Component()
{
	m_lID = -1;
	color[0] = 1.0;
	color[1] = 1.0;
	color[2] = 1.0;
	color[3] = 1.0;
}

Component::~Component()
{

}

Component::Component(double x, double y, double z)
{ 
	color[0] = x;
	color[1] = y;
	color[2] = z;
	color[3] = 1.0;
	this->m_lID = -1;
}