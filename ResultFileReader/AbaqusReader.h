#pragma once
#include "ReaderDLLExport.h"
#include "ResultReader.h"
#include <vector>
#include <string>
#include <map>

class READER_API AbaqusReader: public ResultReader
{
public:
	AbaqusReader();
	~AbaqusReader();

	void LoadSolverFile();
	int GetEntityType(std::string str, int& iEntitySubType);
	void LoadResultFile();

	void ReadElement(int iSubType, std::string buf);
	std::vector<std::string> SplitString(const std::string& str);

	void ReadNode(std::string buf);
	void ReadQuads(std::string buf);
	void ReadTriangles(std::string buf);
	void ReadTetras(std::string buf);
	void ReadPentas(std::string buf);
	void ReadHexas(std::string buf);
	void ReadPyramids(std::string buf);

	std::map<long, int> m_mapNodeIDToIndex;
	int m_iIndex;
};


