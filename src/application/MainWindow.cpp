#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "QVBoxLayout"
#include "QLabel"
#include "QPushButton"
#include "QGroupBox"
#include "QCheckBox"
#include "QFrame"
#include "QComboBox"

#include "AcquisitionManager.h"
#include "ChartWidget.h"
#include "Measurement.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // AcquisitionManager
    auto *acquisitionManager = new AcquisitionManager(this);

    connect(acquisitionManager, &AcquisitionManager::measurementReceived, this, &MainWindow::updateMeasurement);

    // Chart Widget
    auto *chartWidget = new ChartWidget();

    connect(acquisitionManager, &AcquisitionManager::measurementReceived, chartWidget, &ChartWidget::addMeasurement);

    // Database
    database.initialize("measurement.db");
    connect(acquisitionManager, &AcquisitionManager::measurementReceived, this, [this](const Measurement &measurement)
    {
        measurementRepository.insert(measurement);
    });

    // Main Layout
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto *layout = new QVBoxLayout(centralWidget);

    // Top Area
    auto *title = new QLabel("System Data Acquisition");

    // Content Area
    //auto *sourceGroup = new QGroupBox("Data Sources");
    auto *sourceGroup = new QFrame;
    sourceGroup->setFrameShape(QFrame::Box);

    auto *sourceLabel = new QLabel("Select measurement:");

    auto *sourceLayout = new QVBoxLayout(sourceGroup);

    auto *sourceSelector = new QComboBox;

    sourceSelector->addItem("CPU Usage", "cpu");
    sourceSelector->addItem("Memory Usage", "memory");
    sourceSelector->addItem("Disk Usage", "disk");

    acquisitionManager->setSource(sourceSelector->itemData(0).toString());
    chartWidget->setSource(sourceSelector->itemData(0).toString());

    connect(sourceSelector, &QComboBox::currentIndexChanged, this, [this, sourceSelector, chartWidget, acquisitionManager](int index)
    {
        const QString sourceId = sourceSelector->itemData(index).toString();

        acquisitionManager->setSource(sourceId);
        chartWidget->setSource(sourceId);
    });

    sourceLayout->addWidget(sourceLabel);
    sourceLayout->addStretch();
    sourceLayout->addWidget(sourceSelector);
    sourceLayout->addStretch();

    // Graph Area
    auto *graph = new QFrame;
    graph->setFrameShape(QFrame::Box);
    graph->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    auto *graphLabel = new QLabel("Usage Graph");

    auto *graphLayout = new QVBoxLayout(graph);

    graphLayout->addWidget(graphLabel);
    graphLayout->addWidget(chartWidget);
    graphLayout->addStretch();

    cpuValue = new QLabel("Current CPU: -- %");

    graphLayout->addWidget(cpuValue);

    // Content Layout
    auto *contentLayout = new QHBoxLayout;

    contentLayout->addWidget(sourceGroup, 1);
    contentLayout->addWidget(graph, 4);

    // Bottom Area
    auto *buttonLayout = new QHBoxLayout;

    auto *startButton = new QPushButton("Start");
    auto *stopButton = new QPushButton("Stop");

    connect(startButton, &QPushButton::clicked, acquisitionManager, &AcquisitionManager::start);
    connect(stopButton, &QPushButton::clicked, acquisitionManager, &AcquisitionManager::stop);

    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);

    // Layout
    layout->addWidget(title);
    layout->addLayout(contentLayout);
    layout->addLayout(buttonLayout);
}

void MainWindow::updateMeasurement(const Measurement& measurement)
{
    cpuValue->setText(QString("Current CPU: %1 %").arg(measurement.value, 0, 'f', 1));
}

MainWindow::~MainWindow()
{
    delete ui;
}
