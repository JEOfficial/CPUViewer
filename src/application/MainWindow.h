#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "Database.h"
#include "MeasurementRespository.h"

class QLabel;
struct Measurement;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    QLabel *cpuValue;

    Database database;
    MeasurementRespository measurementRepository;

private slots:
    void updateMeasurement(const Measurement& measurement);
};
#endif // MAINWINDOW_H
