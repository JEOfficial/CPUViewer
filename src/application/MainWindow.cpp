#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "QVBoxLayout"
#include "QLabel"
#include "QPushButton"
#include "QGroupBox"
#include "QCheckBox"
#include "QFrame"

#include "AcquisitionManager.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // AcquisitionManager
    auto *acquisitionManager = new AcquisitionManager(this);

    connect(acquisitionManager, &AcquisitionManager::measurementReceived, this, &MainWindow::updateCpuValue);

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

    auto *sourceLabel = new QLabel("CPU Usage Graph");

    auto *sourceLayout = new QVBoxLayout(sourceGroup);

    sourceLayout->addWidget(sourceLabel);
    sourceLayout->addStretch();
    sourceLayout->addWidget(new QCheckBox("CPU"));
    sourceLayout->addWidget(new QCheckBox("Memory"));
    sourceLayout->addWidget(new QCheckBox("Disk"));
    sourceLayout->addWidget(new QCheckBox("Network"));
    sourceLayout->addStretch();

    // Graph Area
    auto *graph = new QFrame;
    graph->setFrameShape(QFrame::Box);
    graph->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    auto *graphLabel = new QLabel("CPU Usage Graph");

    auto *graphLayout = new QVBoxLayout(graph);

    graphLayout->addWidget(graphLabel);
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

void MainWindow::updateCpuValue(double value)
{
    cpuValue->setText(QString("Current CPU: %1 %").arg(value, 0, 'f', 1));
}

MainWindow::~MainWindow()
{
    delete ui;
}
