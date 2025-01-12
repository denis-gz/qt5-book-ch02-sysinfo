#include "CpuWidget.h"
#include "SysInfo.h"

using namespace QtCharts;

CpuWidget::CpuWidget(QWidget* parent)
    : SysInfoWidget(parent)
{
    mSliceLoad = new QPieSlice("CPU Load", 0.0);
    mSliceIdle = new QPieSlice("CPU Idle", 100.0);

    auto pieSeries = new QPieSeries();
    pieSeries->setHoleSize(0.35); // 35%
    pieSeries->append(mSliceLoad);
    pieSeries->append(mSliceIdle);

    auto chart = chartView().chart();
    chart->addSeries(pieSeries);
    chart->setTitle("CPU average load");
}

void CpuWidget::updateSeries()
{
    double cpuLoadAverage = SysInfo::instance().cpuLoadAverage();
    mSliceLoad->setValue(cpuLoadAverage);
    mSliceIdle->setValue(100.0 - cpuLoadAverage);
}

