#include "VisualizationManager.h"
#include "VisualizationView.h"

VisualizationManager::VisualizationManager(QObject* parent)
    : QObject(parent)
{
}

VisualizationManager::~VisualizationManager()
{
    qDeleteAll(m_views);
    m_views.clear();
}

VisualizationView* VisualizationManager::createView()
{
    VisualizationView* view = new VisualizationView();

    m_views.append(view);

    return view;
}

void VisualizationManager::removeView(VisualizationView* view)
{
    if (!view)
        return;

    m_views.removeOne(view);

    delete view;
}

const QVector<VisualizationView*>& VisualizationManager::views() const
{
    return m_views;
}

VisualizationView* VisualizationManager::GetCurrentView()
{
    if (m_views.empty())
        return nullptr;
    return m_views[0];
}
