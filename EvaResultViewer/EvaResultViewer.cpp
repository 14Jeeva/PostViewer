#include "EvaResultViewer.h"
#include "VisualizationView.h"
#include "ImportPanel.h"
#include "VisualizationView.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

EvaResultViewer::EvaResultViewer(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    // Visualization manager
    m_visualizationManager = new VisualizationManager(this);

    // Create visualization view
    VisualizationView* view =
        m_visualizationManager->createView();

    // Main central widget
    QWidget* centralWidget = new QWidget(this);

    // Main vertical layout
    QVBoxLayout* mainLayout =
        new QVBoxLayout(centralWidget);

    mainLayout->setContentsMargins(0, 0, 0, 0);
    //mainLayout->setSpacing(2);

    // --------------------------------------------------
    // TOP - Toolbar
    // --------------------------------------------------

    QFrame* topPanel = new QFrame(centralWidget);

    topPanel->setMinimumHeight(50);
    topPanel->setFrameShape(QFrame::StyledPanel);

    // --------------------------------------------------
    // MIDDLE - Model Tree + Canvas
    // --------------------------------------------------

    QWidget* middleWidget = new QWidget(centralWidget);

    QHBoxLayout* middleLayout =
        new QHBoxLayout(middleWidget);

    middleLayout->setContentsMargins(0, 0, 0, 0);
    //middleLayout->setSpacing(2);

    // LEFT - Model Data Tree
    QFrame* leftPanel = new QFrame(middleWidget);

    leftPanel->setMinimumWidth(200);
    leftPanel->setFrameShape(QFrame::StyledPanel);

    // RIGHT - Visualization Canvas
    middleLayout->addWidget(leftPanel);
    middleLayout->addWidget(view, 1);

    // --------------------------------------------------
    // BOTTOM - Panel
    // --------------------------------------------------
// BOTTOM - Panels
    QFrame* bottomPanel = new QFrame(centralWidget);

    bottomPanel->setMinimumHeight(150);
    bottomPanel->setFrameShape(QFrame::StyledPanel);

    QVBoxLayout* bottomLayout = new QVBoxLayout(bottomPanel);
    bottomLayout->setContentsMargins(0, 0, 0, 0);

    VisualizationView* pView = m_visualizationManager->GetCurrentView();
    ImportPanel* importPanel = new ImportPanel(bottomPanel, pView->GetViewData());
    bottomLayout->addWidget(importPanel);

    // --------------------------------------------------
    // Main Layout
    // --------------------------------------------------

    mainLayout->addWidget(topPanel);
    mainLayout->addWidget(middleWidget, 1);
    mainLayout->addWidget(bottomPanel);

    // Set central widget
    setCentralWidget(centralWidget);

    
}

EvaResultViewer::~EvaResultViewer()
{
}

