
#include "BasePanel.h"
#include <QVBoxLayout>

BasePanel::BasePanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(100, 0, 100, 0);
}
