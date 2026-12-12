#include "ViewData.h"
#include "Geometry.h"

ViewData::ViewData()
    : m_pGeometry(nullptr)
{
}

ViewData::~ViewData()
{
    delete m_pGeometry;
}

void ViewData::setGeometry(Geometry* pGeometry)
{
    if (m_pGeometry == pGeometry)
        return;

    delete m_pGeometry;
    m_pGeometry = pGeometry;
}

Geometry* ViewData::GetGeometry()
{
    return m_pGeometry;
}