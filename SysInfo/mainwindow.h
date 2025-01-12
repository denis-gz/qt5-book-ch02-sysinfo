#pragma once

#include <QMainWindow>

#include "CpuWidget.h"
#include "MemoryWidget.h"

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow* ui;
    CpuWidget mCpuWidget;
    MemoryWidget mMemoryWidget;
};
