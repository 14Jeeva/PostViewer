#include "VisualizationDLLExport.h"


class Geometry;
class VISUALIZATION_API ViewData
{
public:
    ViewData();
    ~ViewData();

    void setGeometry(Geometry* pGeometry);
    Geometry* GetGeometry();

private:
    Geometry* m_pGeometry;
};