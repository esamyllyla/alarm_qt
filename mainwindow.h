#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>

#include <QMediaPlayer>
#include <QAudioOutput>
#include <QLCDNumber>

#include <QTimer>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onStartButton();
    void onStopButton();
    void updateMinute();
    void updateSecond();
    void updateHour();
    void timerDisplayUpdate();

private:
    const int LABEL_WIDTH = 70;
    const int WIDGET_HEIGHT = 30;
    const int WIDGET_PADDING = 20;
    const int SPINBOX_WIDTH = 80;
    const int SPINBOX_HEIGHT = 30;
    const int LCD_SIZE = 50;

    QLabel* secondsLabel;
    QLabel* minutesLabel;
    QLabel* hoursLabel;
    QSpinBox* spinBoxHours;
    QSpinBox* spinBoxMinutes;
    QSpinBox* spinBoxSeconds;
    QPushButton* startButton;
    QPushButton* stopButton;
    QMediaPlayer* mediaPlayer;
    QAudioOutput* audioOutput;
    QLCDNumber* lcdSeconds;
    QLCDNumber* lcdMinutes;
    QLCDNumber* lcdHours;
    QTimer* displayTimer_;

    int totalSeconds_ = 0;
    int hours_ = 0;
    int minutes_ = 0;
    int seconds_ = 0;
};
#endif // MAINWINDOW_H
