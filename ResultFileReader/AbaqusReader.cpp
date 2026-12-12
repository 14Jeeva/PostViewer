#include "AbaqusReader.h"
#include <fstream>
#include <sstream>
#include "Geometry.h"
#include "EntitiesDefines.h"
#include "Vertex.h"
#include "Quad.h"
#include "Triangle.h"
#include "Tetra.h"
#include "Penta.h"
#include "Hexa.h"
#include "Pyramid.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_set>

static const std::unordered_set<std::string> quadTypes =
{
	"S4", "S4R", "S4R5", "S4RS", "S4RSW",
	"S4T", "S4RT", "DS4", "DS4R",
	"M3D4", "M3D4R",
	"CPS4", "CPS4H", "CPS4I", "CPS4IH",
	"CPS4R", "CPS4RH", "CPS4RT", "CPS4T",
	"CPE4", "CPE4H", "CPE4I", "CPE4IH",
	"CPE4R", "CPE4RH", "CPE4RT", "CPE4T",
	"CAX4", "CAX4H", "CAX4I", "CAX4IH",
	"CAX4R", "CAX4RH", "CAX4RT", "CAX4T",
	"CPEG4", "CPEG4H", "CPEG4I", "CPEG4IH",
	"CPEG4R", "CPEG4RH", "CPEG4RT", "CPEG4T",
	"CGAX4", "CGAX4H", "CGAX4R", "CGAX4RH",
	"CGAX4RT", "CGAX4T",
	"AC2D4", "AC2D4R", "ACAX4", "ACAX4R",
	"R3D4", "SFM3D4", "F3D4",
	"COH2D4", "COHAX4",
	"CINPS4", "CINPE4", "CINAX4", "ACIN3D4",
	"DC2D4", "DC2D4E",
	"DCC2D4", "DCC2D4D",
	"DCAX4", "DCAX4E",
	"DCCAX4", "DCCAX4D"
};

static const std::unordered_set<std::string> triaTypes =
{
	"S3", "S3R", "S3RS", "S3RT",
	"STRI3",
	"M3D3", "R3D3", "F3D3", "SFM3D3",
	"CPS3", "CPS3T", "CPS3E",
	"CPE3", "CPE3H", "CPE3T", "CPE3E",
	"CPEG3", "CPEG3H", "CPEG3T", "CPEG3HT",
	"CAX3", "CAX3H", "CAX3T", "CAX3E",
	"CGAX3", "CGAX3H", "CGAX3T", "CGAX3HT",
	"DC2D3", "DC2D3E",
	"DCAX3", "DCAX3E",
	"STRI65",
	"M3D6",
	"CPS6", "CPS6M", "CPS6MT", "CPS6E",
	"CPE6", "CPE6H", "CPE6M", "CPE6MH",
	"CPE6MT", "CPE6MHT", "CPE6E",
	"CPEG6", "CPEG6H", "CPEG6M", "CPEG6MH",
	"CPEG6MT", "CPEG6MHT",
	"CAX6", "CAX6H", "CAX6M", "CAX6MH",
	"CAX6MT", "CAX6MHT",
	"CGAX6", "CGAX6H", "CGAX6M", "CGAX6MH",
	"CGAX6MT", "CGAX6MHT",
	"DC2D6", "DC2D6E",
	"DCAX6", "DCAX6E"
};

static const std::unordered_set<std::string> tetraTypes =
{
	"C3D4",
	"C3D4H",
	"C3D4T",
	"C3D4P",
	"C3D4PH",
	"C3D4E",
	"C3D4A",
	"C3D10",
	"C3D10H",
	"C3D10HS",
	"C3D10M",
	"C3D10MH",
	"C3D10MT",
	"C3D10MHT",
	"C3D10T",
	"C3D10HT",
	"C3D10P",
	"C3D10PH",
	"C3D10MP",
	"C3D10MPH",
	"C3D10MPT",
	"C3D10PT",
	"C3D10PHT",
	"C3D10E",
	"DC3D4",
	"DC3D10",
	"DC3D4E",
	"DC3D10E",
	"AC3D4",
	"AC3D10",
	"Q3D10M",
	"Q3D10MH",
	"C3D4A"
};

static const std::unordered_set<std::string> pentaTypes =
{
	"C3D6",
	"C3D6H",
	"C3D6T",
	"C3D6P",
	"C3D6E",
	"C3D15",
	"C3D15H",
	"C3D15V",
	"C3D15T",
	"C3D15P",
	"C3D15E",
	"DC3D6",
	"DC3D15",
	"AC3D6",
	"AC3D15"
};

static const std::unordered_set<std::string> hexaTypes =
{
	"C3D8",
	"C3D8H",
	"C3D8I",
	"C3D8IH",
	"C3D8R",
	"C3D8RH",
	"C3D8RT",
	"C3D8T",
	"C3D8HT",
	"C3D8P",
	"C3D8PH",
	"C3D8RP",
	"C3D8RPH",
	"C3D8E",
	"C3D20",
	"C3D20H",
	"C3D20R",
	"C3D20RH",
	"C3D20RT",
	"C3D20T",
	"C3D20HT",
	"C3D20P",
	"C3D20PH",
	"C3D20RP",
	"C3D20RPH",
	"C3D20E",
	"C3D27",
	"C3D27H",
	"C3D27R",
	"C3D27RH",
	"DC3D8",
	"DC3D8E",
	"DC3D20",
	"DC3D20E",
	"DC3D27",
	"AC3D8",
	"AC3D20",
	"AC3D27"
};

static const std::unordered_set<std::string> pyramidTypes =
{
	"C3D5",
	"C3D13",
	"DC3D5",
	"DC3D13",
	"AC3D5",
	"AC3D13"
};

AbaqusReader::AbaqusReader()
{
	m_iIndex = -1;
}	

AbaqusReader::~AbaqusReader()
{
}	

void AbaqusReader::LoadSolverFile()
{
	std::ifstream file(m_strSolverFilePath);
	if (!file.is_open())
	{
		return;
	}

	std::string buf;
	int iEntityType = -1;
	int iEntitySubType = -1;
	m_pGeometry = new Geometry();
	while (std::getline(file, buf))
	{		
		if (buf.find("*") != std::string::npos)
		{
			iEntityType = GetEntityType(buf, iEntitySubType);
			continue;			
		}

		switch (iEntityType)
		{
		case EntityType::NODE:
		{
			ReadNode(buf);
		}break;
		case EntityType::ELEMENT:
		{
			switch (iEntitySubType)
			{
			case ElementType::QUAD:
			{
				ReadQuads(buf);
				break;
			}
			case ElementType::TRIANGLE:
			{
				ReadTriangles(buf);
				break;
			}
			case ElementType::TETRA:
			{
				ReadTetras(buf);
				break;
			}
			case ElementType::PYRAMID:
			{
				ReadPyramids(buf);
				break;
			}
			case ElementType::PENTA:
			{
				ReadPentas(buf);
				break;
			}
			case ElementType::HEXA:
			{
				ReadHexas(buf);
				break;
			}
			default:
				break;
			}
		}break;
		default:
			break;
		}
	}
}

int AbaqusReader::GetEntityType(std::string str, int& iEntitySubType)
{
	// Normalize case and remove whitespace.
	str.erase(
		std::remove_if(str.begin(), str.end(),
			[](unsigned char ch)
			{
				return std::isspace(ch);
			}),
		str.end());

	std::transform(
		str.begin(), str.end(), str.begin(),
		[](unsigned char ch)
		{
			return static_cast<char>(std::toupper(ch));
		});

	if (str.rfind("*NODE", 0) == 0)
	{
		return EntityType::NODE;
	}
	else if (str.rfind("*ELEMENT", 0) == 0)
	{
		const auto typePos = str.find("TYPE=");
		if (typePos == std::string::npos)
			return EntityType::ELEMENT;

		const auto typeStart = typePos + 5;
		const auto typeEnd = str.find(',', typeStart);

		const std::string type = str.substr(
			typeStart,
			typeEnd == std::string::npos
			? std::string::npos
			: typeEnd - typeStart);

		if (quadTypes.find(type) != quadTypes.end())
			iEntitySubType = ElementType::QUAD;

		if (triaTypes.find(type) != triaTypes.end())
			iEntitySubType = ElementType::TRIANGLE;

		if (tetraTypes.find(type) != tetraTypes.end())
			iEntitySubType = ElementType::TETRA;

		if (pentaTypes.find(type) != pentaTypes.end())
			iEntitySubType = ElementType::PENTA;

		if (hexaTypes.find(type) != hexaTypes.end())
			iEntitySubType = ElementType::HEXA;

		if (pyramidTypes.find(type) != pyramidTypes.end())
			iEntitySubType = ElementType::PYRAMID;

		return EntityType::ELEMENT;
	}
}

void AbaqusReader::LoadResultFile()
{
	
}

void AbaqusReader::ReadNode(std::string buf)
{
	if (buf.empty())
		return;

	std::vector<std::string> tokens = SplitString(buf);
	if (tokens.size() < 4)
		return;

	Vertex* pVert = new Vertex();
	pVert->m_lID = std::stol(tokens[0]);
	pVert->x = std::stod(tokens[1]);
	pVert->y = std::stod(tokens[2]);
	pVert->z = std::stod(tokens[3]);

	m_pGeometry->AddVertex(pVert);
	m_mapNodeIDToIndex[pVert->m_lID] = ++m_iIndex;
}

std::vector<std::string> AbaqusReader::SplitString(const std::string& str)
{
	std::vector<std::string> tokens;
	std::stringstream ss(str);
	std::string token;

	while (std::getline(ss, token, ','))
	{
		tokens.push_back(token);
	}

	return tokens;
}

void AbaqusReader::ReadQuads(std::string buf)
{
	const std::vector<std::string> tokens = SplitString(buf);

	constexpr size_t QUAD_NODE_COUNT = 4;

	if (tokens.size() < QUAD_NODE_COUNT + 1)
		return;

	const long elementID = std::stol(tokens[0]);
	double nodeIndices[QUAD_NODE_COUNT];

	for (size_t i = 0; i < QUAD_NODE_COUNT; ++i)
	{
		const long nodeID = std::stol(tokens[i + 1]);

		const auto it = m_mapNodeIDToIndex.find(nodeID);
		if (it == m_mapNodeIDToIndex.end())
			return;

		nodeIndices[i] = static_cast<double>(it->second);
	}

	auto* pQuad = new Quad();
	pQuad->m_lID = elementID;
	pQuad->v = new double[QUAD_NODE_COUNT];

	for (size_t i = 0; i < QUAD_NODE_COUNT; ++i)
		pQuad->v[i] = nodeIndices[i];

	m_pGeometry->AddQuad(pQuad);
}

void AbaqusReader::ReadTriangles(std::string buf)
{
	const std::vector<std::string> tokens = SplitString(buf);

	constexpr size_t TRIANGLE_NODE_COUNT = 3;

	if (tokens.size() < TRIANGLE_NODE_COUNT + 1)
		return;

	const long elementID = std::stol(tokens[0]);
	double nodeIndices[TRIANGLE_NODE_COUNT];

	for (size_t i = 0; i < TRIANGLE_NODE_COUNT; ++i)
	{
		const long nodeID = std::stol(tokens[i + 1]);

		const auto it = m_mapNodeIDToIndex.find(nodeID);
		if (it == m_mapNodeIDToIndex.end())
			return;

		nodeIndices[i] = static_cast<double>(it->second);
	}

	auto* pTriangle = new Triangle();
	pTriangle->m_lID = elementID;
	pTriangle->v = new double[TRIANGLE_NODE_COUNT];

	for (size_t i = 0; i < TRIANGLE_NODE_COUNT; ++i)
		pTriangle->v[i] = nodeIndices[i];

	m_pGeometry->AddTriangle(pTriangle);
}

void AbaqusReader::ReadTetras(std::string buf)
{
	const std::vector<std::string> tokens = SplitString(buf);

	constexpr size_t TETRA_NODE_COUNT = 4;

	if (tokens.size() < TETRA_NODE_COUNT + 1)
		return;

	const long elementID = std::stol(tokens[0]);
	double nodeIndices[TETRA_NODE_COUNT];

	for (size_t i = 0; i < TETRA_NODE_COUNT; ++i)
	{
		const long nodeID = std::stol(tokens[i + 1]);

		const auto it = m_mapNodeIDToIndex.find(nodeID);
		if (it == m_mapNodeIDToIndex.end())
			return;

		nodeIndices[i] = static_cast<double>(it->second);
	}

	auto* pTetra = new Tetra();
	pTetra->m_lID = elementID;
	pTetra->v = new double[TETRA_NODE_COUNT];

	for (size_t i = 0; i < TETRA_NODE_COUNT; ++i)
		pTetra->v[i] = nodeIndices[i];

	m_pGeometry->AddTetra(pTetra);
}

void AbaqusReader::ReadPentas(std::string buf)
{
	const std::vector<std::string> tokens = SplitString(buf);

	constexpr size_t PENTA_NODE_COUNT = 6;

	if (tokens.size() < PENTA_NODE_COUNT + 1)
		return;

	const long elementID = std::stol(tokens[0]);
	double nodeIndices[PENTA_NODE_COUNT];

	for (size_t i = 0; i < PENTA_NODE_COUNT; ++i)
	{
		const long nodeID = std::stol(tokens[i + 1]);

		const auto it = m_mapNodeIDToIndex.find(nodeID);
		if (it == m_mapNodeIDToIndex.end())
			return;

		nodeIndices[i] = static_cast<double>(it->second);
	}

	auto* pPenta = new Penta();
	pPenta->m_lID = elementID;
	pPenta->v = new double[PENTA_NODE_COUNT];

	for (size_t i = 0; i < PENTA_NODE_COUNT; ++i)
		pPenta->v[i] = nodeIndices[i];

	m_pGeometry->AddPenta(pPenta);
}

void AbaqusReader::ReadHexas(std::string buf)
{
	const std::vector<std::string> tokens = SplitString(buf);

	constexpr size_t HEXA_NODE_COUNT = 8;

	if (tokens.size() < HEXA_NODE_COUNT + 1)
		return;

	const long elementID = std::stol(tokens[0]);
	double nodeIndices[HEXA_NODE_COUNT];

	for (size_t i = 0; i < HEXA_NODE_COUNT; ++i)
	{
		const long nodeID = std::stol(tokens[i + 1]);

		const auto it = m_mapNodeIDToIndex.find(nodeID);
		if (it == m_mapNodeIDToIndex.end())
			return;

		nodeIndices[i] = static_cast<double>(it->second);
	}

	auto* pHexa = new Hexa();
	pHexa->m_lID = elementID;
	pHexa->v = new double[HEXA_NODE_COUNT];

	for (size_t i = 0; i < HEXA_NODE_COUNT; ++i)
		pHexa->v[i] = nodeIndices[i];

	m_pGeometry->AddHexa(pHexa);
}

void AbaqusReader::ReadPyramids(std::string buf)
{
	const std::vector<std::string> tokens = SplitString(buf);

	constexpr size_t PYRAMID_NODE_COUNT = 5;

	if (tokens.size() < PYRAMID_NODE_COUNT + 1)
		return;

	const long elementID = std::stol(tokens[0]);
	double nodeIndices[PYRAMID_NODE_COUNT];

	for (size_t i = 0; i < PYRAMID_NODE_COUNT; ++i)
	{
		const long nodeID = std::stol(tokens[i + 1]);

		const auto it = m_mapNodeIDToIndex.find(nodeID);
		if (it == m_mapNodeIDToIndex.end())
			return;

		nodeIndices[i] = static_cast<double>(it->second);
	}

	auto* pPyramid = new Pyramid();
	pPyramid->m_lID = elementID;
	pPyramid->v = new double[PYRAMID_NODE_COUNT];

	for (size_t i = 0; i < PYRAMID_NODE_COUNT; ++i)
		pPyramid->v[i] = nodeIndices[i];

	m_pGeometry->AddPyramid(pPyramid);
}