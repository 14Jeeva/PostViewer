#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_EvaResultViewer.h"
#include "VisualizationManager.h"

class EvaResultViewer : public QMainWindow
{
    Q_OBJECT

public:
    EvaResultViewer(QWidget* parent = nullptr);
    ~EvaResultViewer();

private:
    Ui::MainWindowClass ui;

    VisualizationManager* m_visualizationManager;
};