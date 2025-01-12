#pragma once

#include "SysInfoWidget.h"

#include <QPieSeries>


class CpuWidget: public SysInfoWidget
{
    Q_OBJECT
public:
    explicit CpuWidget(QWidget* parent = nullptr);

protected slots:
    void updateSeries() override;

private:
    QtCharts::QPieSlice* mSliceLoad;
    QtCharts::QPieSlice* mSliceIdle;
};

