#include "mainwindow.h"
#include <QIcon>
#include <QFont>
#include <QPalette>
#include <QStyle>
#include <random>
#include <chrono>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , isRunning(false)
    , ledState(false)
    , currentTemperature(0.0)
    , minTemperature(20)
    , maxTemperature(35)
{
    setupUI();

    tempTimer = new QTimer(this);
    tempTimer->setInterval(2000);

    jsonTimer = new QTimer(this);
    jsonTimer->setInterval(5000);

    ledTimerDisplay = new QTimer(this);
    ledTimerDisplay->setInterval(10);

    connect(tempTimer, &QTimer::timeout, this, &MainWindow::measureTemperature);
    connect(jsonTimer, &QTimer::timeout, this, &MainWindow::sendJsonPacket);
    connect(ledTimerDisplay, &QTimer::timeout, this, &MainWindow::updateLedTimer);
    connect(startStopButton, &QPushButton::clicked, this, &MainWindow::onStartStopClicked);
    connect(ledOnButton, &QPushButton::clicked, this, &MainWindow::onLedOnClicked);
    connect(ledOffButton, &QPushButton::clicked, this, &MainWindow::onLedOffClicked);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle("Temperature Monitor");
    resize(500, 400);

    setupToolBar();

    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    setupMainPage();
    setupSettingsPage();

    stackedWidget->setCurrentIndex(0);
}

void MainWindow::setupToolBar()
{
    toolBar = addToolBar("Navigation");
    toolBar->setMovable(false);

    QAction *mainPageAction = toolBar->addAction("Главная");
    QAction *settingsPageAction = toolBar->addAction("Настройки");

    connect(mainPageAction, &QAction::triggered, this, &MainWindow::navigateToMain);
    connect(settingsPageAction, &QAction::triggered, this, &MainWindow::navigateToSettings);
}

void MainWindow::setupMainPage()
{
    QWidget *mainPage = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(mainPage);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 20, 20, 20);

    startStopButton = new QPushButton("Старт");
    startStopButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #4CAF50;"
        "   color: white;"
        "   border: none;"
        "   padding: 10px;"
        "   border-radius: 5px;"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "   min-height: 30px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #3d8b40;"
        "}"
        );
    layout->addWidget(startStopButton);

    QLabel *tempTitleLabel = new QLabel("Температура:");
    tempTitleLabel->setFont(QFont("Arial", 12));
    layout->addWidget(tempTitleLabel);

    temperatureLabel = new QLabel("--.-°C");
    temperatureLabel->setFont(QFont("Arial", 36, QFont::Bold));
    temperatureLabel->setAlignment(Qt::AlignCenter);
    temperatureLabel->setStyleSheet(
        "QLabel {"
        "   background-color: #f0f0f0;"
        "   border: 2px solid #ccc;"
        "   border-radius: 10px;"
        "   padding: 20px;"
        "   color: #333;"
        "}"
        );
    layout->addWidget(temperatureLabel);

    QLabel *ledTitleLabel = new QLabel("Светодиод:");
    ledTitleLabel->setFont(QFont("Arial", 12));
    layout->addWidget(ledTitleLabel);

    ledIndicator = new QLabel();
    ledIndicator->setFixedSize(100, 100);
    ledIndicator->setAlignment(Qt::AlignCenter);
    ledIndicator->setStyleSheet(
        "QLabel {"
        "   background-color: #808080;"
        "   border: 3px solid #333;"
        "   border-radius: 50px;"
        "}"
        );

    QHBoxLayout *ledLayout = new QHBoxLayout();
    ledLayout->addStretch();
    ledLayout->addWidget(ledIndicator);
    ledLayout->addStretch();
    layout->addLayout(ledLayout);

    QHBoxLayout *buttonLayout = new QHBoxLayout();

    ledOnButton = new QPushButton("LED ON");
    ledOnButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #f44336;"
        "   color: white;"
        "   border: none;"
        "   padding: 10px;"
        "   border-radius: 5px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   min-height: 40px;"
        "   min-width: 120px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #d32f2f;"
        "}"
        );

    ledOffButton = new QPushButton("LED OFF");
    ledOffButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #2196F3;"
        "   color: white;"
        "   border: none;"
        "   padding: 10px;"
        "   border-radius: 5px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   min-height: 40px;"
        "   min-width: 120px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1976D2;"
        "}"
        );

    buttonLayout->addWidget(ledOnButton);
    buttonLayout->addWidget(ledOffButton);
    layout->addLayout(buttonLayout);

    ledTimerLabel = new QLabel("Время работы светодиода: 00:00.000");
    ledTimerLabel->setFont(QFont("Courier New", 12));
    ledTimerLabel->setAlignment(Qt::AlignCenter);
    ledTimerLabel->setStyleSheet(
        "QLabel {"
        "   background-color: #e0e0e0;"
        "   border: 1px solid #999;"
        "   border-radius: 5px;"
        "   padding: 10px;"
        "}"
        );
    layout->addWidget(ledTimerLabel);

    layout->addStretch();

    stackedWidget->addWidget(mainPage);
}

void MainWindow::setupSettingsPage()
{
    QWidget *settingsPage = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(settingsPage);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 20, 20, 20);

    QLabel *settingsTitle = new QLabel("Настройки датчика температуры");
    settingsTitle->setFont(QFont("Arial", 14, QFont::Bold));
    settingsTitle->setAlignment(Qt::AlignCenter);
    layout->addWidget(settingsTitle);

    QGroupBox *rangeGroup = new QGroupBox("Диапазон температуры");
    QVBoxLayout *rangeLayout = new QVBoxLayout(rangeGroup);

    QHBoxLayout *minLayout = new QHBoxLayout();
    QLabel *minLabel = new QLabel("Минимальная температура (°C):");
    minLabel->setFont(QFont("Arial", 11));
    minTempSpinBox = new QSpinBox();
    minTempSpinBox->setRange(-50, 150);
    minTempSpinBox->setValue(minTemperature);
    minTempSpinBox->setSuffix(" °C");
    minTempSpinBox->setFont(QFont("Arial", 11));
    minLayout->addWidget(minLabel);
    minLayout->addWidget(minTempSpinBox);
    minLayout->addStretch();

    QHBoxLayout *maxLayout = new QHBoxLayout();
    QLabel *maxLabel = new QLabel("Максимальная температура (°C):");
    maxLabel->setFont(QFont("Arial", 11));
    maxTempSpinBox = new QSpinBox();
    maxTempSpinBox->setRange(-50, 150);
    maxTempSpinBox->setValue(maxTemperature);
    maxTempSpinBox->setSuffix(" °C");
    maxTempSpinBox->setFont(QFont("Arial", 11));
    maxLayout->addWidget(maxLabel);
    maxLayout->addWidget(maxTempSpinBox);
    maxLayout->addStretch();

    rangeLayout->addLayout(minLayout);
    rangeLayout->addLayout(maxLayout);
    layout->addWidget(rangeGroup);

    connect(minTempSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            [this](int value) {
                minTemperature = value;
                if (minTemperature > maxTemperature) {
                    maxTempSpinBox->setValue(minTemperature);
                }
            });

    connect(maxTempSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            [this](int value) {
                maxTemperature = value;
                if (maxTemperature < minTemperature) {
                    minTempSpinBox->setValue(maxTemperature);
                }
            });

    layout->addStretch();

    stackedWidget->addWidget(settingsPage);
}

void MainWindow::onStartStopClicked()
{
    isRunning = !isRunning;

    if (isRunning) {
        startStopButton->setText("Стоп");
        startStopButton->setStyleSheet(
            "QPushButton {"
            "   background-color: #f44336;"
            "   color: white;"
            "   border: none;"
            "   padding: 10px;"
            "   border-radius: 5px;"
            "   font-size: 16px;"
            "   font-weight: bold;"
            "   min-height: 30px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #d32f2f;"
            "}"
            );

        tempTimer->start();
        jsonTimer->start();

        if (ledState) {
            ledTimerDisplay->start();
            ledElapsed.start();
        }

        measureTemperature();
    } else {
        startStopButton->setText("Старт");
        startStopButton->setStyleSheet(
            "QPushButton {"
            "   background-color: #4CAF50;"
            "   color: white;"
            "   border: none;"
            "   padding: 10px;"
            "   border-radius: 5px;"
            "   font-size: 16px;"
            "   font-weight: bold;"
            "   min-height: 30px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #45a049;"
            "}"
            );

        tempTimer->stop();
        jsonTimer->stop();
        ledTimerDisplay->stop();
    }
}

void MainWindow::onLedOnClicked()
{
    if (!ledState) {
        ledState = true;
        updateLedState();

        if (isRunning) {
            ledTimerDisplay->start();
            ledElapsed.start();
        }

        if (isRunning) {
            sendJsonPacket();
        }
    }
}

void MainWindow::onLedOffClicked()
{
    if (ledState) {
        ledState = false;
        updateLedState();
        ledTimerDisplay->stop();

        if (isRunning) {
            sendJsonPacket();
        }
    }
}

void MainWindow::measureTemperature()
{
    if (!isRunning) return;

    currentTemperature = generateTemperature();

    temperatureLabel->setText(QString("%1°C").arg(currentTemperature, 0, 'f', 1));

    if (currentTemperature > 30.0 && !ledState) {
        ledState = true;
        updateLedState();
        ledTimerDisplay->start();
        ledElapsed.start();
    } else if (currentTemperature <= 30.0 && ledState) {
        ledState = false;
        updateLedState();
        ledTimerDisplay->stop();
    }
}

double MainWindow::generateTemperature()
{
    int currentMin = minTempSpinBox->value();
    int currentMax = maxTempSpinBox->value();

    if (currentMin >= currentMax) {
        currentMax = currentMin + 1;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(currentMin, currentMax);

    return dis(gen);
}

void MainWindow::updateLedState()
{
    if (ledState) {
        ledIndicator->setStyleSheet(
            "QLabel {"
            "   background-color: #ff0000;"
            "   border: 3px solid #333;"
            "   border-radius: 50px;"
            "   color: white;"
            "}"
            );
        ledIndicator->setText("ON");
        ledIndicator->setFont(QFont("Arial", 16, QFont::Bold));
    } else {
        ledIndicator->setStyleSheet(
            "QLabel {"
            "   background-color: #808080;"
            "   border: 3px solid #333;"
            "   border-radius: 50px;"
            "   color: #333;"
            "}"
            );
        ledIndicator->setText("OFF");
        ledIndicator->setFont(QFont("Arial", 12, QFont::Bold));
    }
}

void MainWindow::updateLedTimer()
{
    if (!ledState || !isRunning) return;

    qint64 elapsed = ledElapsed.elapsed();
    int seconds = elapsed / 1000;
    int milliseconds = elapsed % 1000;
    int minutes = seconds / 60;
    seconds = seconds % 60;

    ledTimerLabel->setText(
        QString("Время работы светодиода: %1:%2.%3")
            .arg(minutes, 2, 10, QChar('0'))
            .arg(seconds, 2, 10, QChar('0'))
            .arg(milliseconds, 3, 10, QChar('0'))
        );
}

void MainWindow::sendJsonPacket()
{
    if (!isRunning) return;

    QJsonObject jsonObj;
    jsonObj["temp"] = QJsonValue::fromVariant(currentTemperature);
    jsonObj["led"] = ledState ? "ON" : "OFF";

    QJsonDocument jsonDoc(jsonObj);
    QString jsonString = jsonDoc.toJson(QJsonDocument::Compact);

    qDebug() << "JSON Packet:" << jsonString;
}

void MainWindow::navigateToMain()
{
    stackedWidget->setCurrentIndex(0);
}

void MainWindow::navigateToSettings()
{
    stackedWidget->setCurrentIndex(1);
}
