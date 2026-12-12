
#pragma once

#include "BasePanel.h"
#include "ResultReader.h"

class QLineEdit;
class ViewData;

class ImportPanel : public BasePanel
{
    Q_OBJECT

public:
    explicit ImportPanel(QWidget* parent = nullptr, ViewData* m_pViewData = nullptr);

    QString panelName() const override;

    void CreateUI();

private slots:
    void OnBrowseSolverFile();
    void OnBrowseResultFile();
	void OnImportFiles();
    ResultReader* GetValidFileReader(std::string strFilePath);

private:
    QLineEdit* m_solverFilePath = nullptr;
    QLineEdit* m_resultFilePath = nullptr;
    ViewData* m_pViewData;
};
