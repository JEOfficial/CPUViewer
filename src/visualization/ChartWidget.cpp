#include "ChartWidget.h"
#include "Measurement.h"

#include <QChart>
#include <QValueAxis>

ChartWidget::ChartWidget(QWidget *parent) : QChartView(parent)
{
    series = new QLineSeries();

    auto *chart = new QChart();

    chart->addSeries(series);
    chart->setTitle("CPU Usage");

    axisX = new QValueAxis();
    axisY = new QValueAxis();

    axisX->setTitleText("Time (s)");
    axisY->setTitleText("CPU (%)");

    axisX->setRange(0, 60);
    axisY->setRange(0, 60);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    setChart(chart);

    setRenderHint(QPainter::Antialiasing);
}

void ChartWidget::addMeasurement(const Measurement& measurement)
{
    if(measurement.sourceId != selectedSourceId)
    {
        return;
    }

    series->append(elapsedSeconds, measurement.value);

    elapsedSeconds += 1.0;

    while(series->count() > 60)
    {
        series->remove(0);
    }

    if(elapsedSeconds > 60.0)
    {
        axisX->setRange(elapsedSeconds - 60.0, elapsedSeconds);
    }
}

void ChartWidget::setSource(const QString &sourceId)
{
    selectedSourceId = sourceId;

    series->clear();

    elapsedSeconds = 0.0;

    axisX->setRange(0, 60);
}