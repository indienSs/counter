#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QElapsedTimer>
#include <QToolBar>
#include <QAction>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpinBox>
#include <QGroupBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartStopClicked();
    void onLedOnClicked();
    void onLedOffClicked();
    void measureTemperature();
    void sendJsonPacket();
    void updateLedTimer();
    void navigateToMain();
    void navigateToSettings();

private:
    void setupUI();
    void setupToolBar();
    void setupMainPage();
    void setupSettingsPage();
    void updateLedState();
    double generateTemperature();

    QTimer *tempTimer;
    QTimer *jsonTimer;
    QTimer *ledTimerDisplay;
    QElapsedTimer ledElapsed;

    QToolBar *toolBar;
    QStackedWidget *stackedWidget;

    QPushButton *startStopButton;
    QLabel *temperatureLabel;
    QLabel *ledIndicator;
    QPushButton *ledOnButton;
    QPushButton *ledOffButton;
    QLabel *ledTimerLabel;

    QSpinBox *minTempSpinBox;
    QSpinBox *maxTempSpinBox;

    bool isRunning;
    bool ledState;
    double currentTemperature;
    int minTemperature;
    int maxTemperature;
};

#endif // MAINWINDOW_H
