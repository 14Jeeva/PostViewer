#pragma once
#include "ReaderDLLExport.h"
#include <string>

class Geometry;
class READER_API ResultReader
{
public:
	ResultReader();
	virtual ~ResultReader();

	virtual void LoadSolverFile();
	virtual void LoadResultFile();

	std::string m_strSolverFilePath;
	std::string m_strResultFilePath;

	Geometry* GetGeometry();
protected:
	Geometry* m_pGeometry;
};

