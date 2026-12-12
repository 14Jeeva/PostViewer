
#include "ImportPanel.h"
#include "ResultReader.h"
#include "AbaqusReader.h"
#include "ViewData.h"
#include "Geometry.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QMessageBox>

ImportPanel::ImportPanel(QWidget* parent, ViewData* pViewData)
    : BasePanel(parent)
{
    m_pViewData = pViewData;
    CreateUI();
}

QString ImportPanel::panelName() const
{
    return "Import";
}

void ImportPanel::CreateUI()
{
    auto* mainLayout = qobject_cast<QVBoxLayout*>(layout());

    // Panel title
    auto* title = new QLabel("Import Solver / Result Files", this);
    title->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        "padding: 4px;"
    );

    mainLayout->addWidget(title);

    // Solver file row
    auto* solverLayout = new QHBoxLayout();

    auto* solverLabel = new QLabel("Solver File:", this);
    solverLabel->setStyleSheet("font-weight: bold;");
    m_solverFilePath = new QLineEdit(this);
    m_solverFilePath->setReadOnly(true);
    m_solverFilePath->setPlaceholderText(
        "Select a solver input file..."
    );
    m_solverFilePath->setFixedWidth(500);


    auto* browseButton1 = new QPushButton("Browse...", this);
    browseButton1->setFixedSize(90, 28);

    connect(
        browseButton1,
        &QPushButton::clicked,
        this,
        &ImportPanel::OnBrowseSolverFile
    );

    solverLayout->addWidget(solverLabel, 0);
    solverLayout->addWidget(m_solverFilePath, 0);
    solverLayout->addWidget(browseButton1, 0);
    solverLayout->addStretch(1);

    // result file row
    auto* resultLayout = new QHBoxLayout();

    auto* resultLabel = new QLabel("Result File:", this);
    resultLabel->setStyleSheet("font-weight: bold;");

    m_resultFilePath = new QLineEdit(this);
    m_resultFilePath->setReadOnly(true);
    m_resultFilePath->setPlaceholderText(
        "Select a result input file..."
    );
    m_resultFilePath->setFixedWidth(500);


    auto* browseButton2 = new QPushButton("Browse...", this);
    browseButton2->setFixedSize(90, 28);

    connect(
        browseButton2,
        &QPushButton::clicked,
        this,
        &ImportPanel::OnBrowseResultFile
    );

    resultLayout->addWidget(resultLabel, 0);
    resultLayout->addWidget(m_resultFilePath, 0);
    resultLayout->addWidget(browseButton2, 0);
    resultLayout->addStretch(1);

    // Import button
    auto* importButton = new QPushButton("Import", this);
    importButton->setFixedSize(90, 20);
    importButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #003366;"
        "   color: white;"
        "   font-weight: bold;"
        "   border: 1px solid #002244;"
        "   border-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #004080;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #001A33;"
        "}"
    );

    connect(
        importButton,
        &QPushButton::clicked,
        this,
        &ImportPanel::OnImportFiles
    );

    mainLayout->addLayout(solverLayout);
    mainLayout->addLayout(resultLayout);

    auto* importLayout = new QHBoxLayout();
    importLayout->addSpacing(574);  // Align below the Browse buttons
    importLayout->addWidget(importButton);
    importLayout->addStretch();

    mainLayout->addLayout(importLayout);
    mainLayout->addStretch();
}

void ImportPanel::OnBrowseSolverFile()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Solver File",
        QString(),
        "Solver Input Files (*.inp);;All Files (*.*)"
    );

    if (!filePath.isEmpty())
    {
        m_solverFilePath->setText(filePath);
    }
}

void ImportPanel::OnBrowseResultFile()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Result File",
        QString(),
        "Result Input Files (*.odb);;All Files (*.*)"
    );

    if (!filePath.isEmpty())
    {
        m_resultFilePath->setText(filePath);
    }
}

void ImportPanel::OnImportFiles()
{
	std::string strSolverFilePath = m_solverFilePath->text().toStdString();
	std::string strResultFilePath = m_resultFilePath->text().toStdString();

    if(strSolverFilePath.empty() && strResultFilePath.empty())
    {
        QMessageBox::warning(this, "Import Files", "Please select solver and result files.");
        return;
    }


    if (!strSolverFilePath.empty() && strResultFilePath.empty())
    {
        auto reply = QMessageBox::question(
            this,
            "Import Files",
            "Do you want to continue without importing the result file?",
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
        );

        if (reply == QMessageBox::No)
            return;
    }

    if (strSolverFilePath.empty() && !strResultFilePath.empty())
    {
        auto reply = QMessageBox::question(
            this,
            "Import Files",
            "Do you want to continue without importing the solver file?",
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
        );

        if (reply == QMessageBox::No)
            return;
    }

    ResultReader* pReader = GetValidFileReader(strSolverFilePath);
	if (!pReader)
	{
		QMessageBox::warning(this, "Import Files", "Invalid solver file format.");
		return;
	}

    pReader->m_strSolverFilePath = strSolverFilePath;
    pReader->LoadSolverFile();
	Geometry* pGeometry = pReader->GetGeometry();
    pGeometry->m_bGeometryChanged = true;
    m_pViewData->setGeometry(pGeometry);
}

ResultReader* ImportPanel::GetValidFileReader(std::string strFilePath)
{
	QString filePath = QString::fromStdString(strFilePath);
	if (filePath.contains(".inp", Qt::CaseInsensitive))
	{
		return new AbaqusReader(); // Abaqus solver file
	}
    return nullptr;
}
