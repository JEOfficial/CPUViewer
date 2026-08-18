#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QChartView>
#include <QLineSeries>

QT_BEGIN_NAMESPACE
class QValueAxis;
QT_END_NAMESPACE

struct Measurement;

class ChartWidget : public QChartView
{
    Q_OBJECT

public:
    explicit ChartWidget(QWidget *parent = nullptr);

public slots:
    void addMeasurement(const Measurement& measurement);

    void setSource(const QString &sourceId);

private:
    QLineSeries *series;
    QValueAxis *axisX;
    QValueAxis *axisY;

    double elapsedSeconds = 0.0;

    QString selectedSourceId;
};

#endif // CHARTWIDGET_H
