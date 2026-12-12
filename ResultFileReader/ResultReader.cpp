#include "ResultReader.h"
#include "Geometry.h"

ResultReader::ResultReader()
{
	m_pGeometry = nullptr;
}

ResultReader::~ResultReader()
{
}	

void ResultReader::LoadSolverFile()
{
}

void ResultReader::LoadResultFile()
{
}

Geometry* ResultReader::GetGeometry()
{
	return m_pGeometry;
}