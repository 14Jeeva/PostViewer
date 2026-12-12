#pragma once

#include <QWidget>

class BasePanel : public QWidget
{
    Q_OBJECT

public:
    explicit BasePanel(QWidget* parent = nullptr);
    ~BasePanel() override = default;

    virtual QString panelName() const = 0;
};
