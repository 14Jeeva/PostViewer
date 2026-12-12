#pragma once

#include <QObject>
#include <QVector>
#include <QWidget>
#include "VisualizationDLLExport.h"

class VisualizationView;

class VISUALIZATION_API VisualizationManager : public QObject
{

public:
    explicit VisualizationManager(QObject* parent = nullptr);
    ~VisualizationManager();

    VisualizationView* createView();
    void removeView(VisualizationView* view);

    const QVector<VisualizationView*>& views() const;

    VisualizationView* GetCurrentView();
private:
    QVector<VisualizationView*> m_views;
};