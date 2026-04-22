#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->setGeometry(50,50,200,200);

    mediaPlayer = new QMediaPlayer();
    audioOutput = new QAudioOutput();

    mediaPlayer->setAudioOutput(audioOutput);
    mediaPlayer->setSource(QUrl::fromLocalFile("chimewestminster.mp3"));
    audioOutput->setVolume(0.8);

    spinBoxSeconds = new QSpinBox(this);
    spinBoxSeconds->setGeometry(LABEL_WIDTH + WIDGET_PADDING,
                                WIDGET_PADDING + 50,
                                SPINBOX_WIDTH, SPINBOX_HEIGHT);
    spinBoxSeconds->setRange(0, 59);

    secondsLabel = new QLabel("seconds: ", this);
    secondsLabel->setGeometry(WIDGET_PADDING, WIDGET_PADDING + 50, LABEL_WIDTH, 30);

    spinBoxMinutes = new QSpinBox(this);
    spinBoxMinutes->setGeometry(LABEL_WIDTH + WIDGET_PADDING,
                                WIDGET_PADDING + 50 + SPINBOX_HEIGHT,
                                SPINBOX_WIDTH, SPINBOX_HEIGHT);
    spinBoxMinutes->setRange(0, 59);

    minutesLabel = new QLabel("minutes: ", this);
    minutesLabel->setGeometry(WIDGET_PADDING,
                              WIDGET_PADDING + 50 + SPINBOX_HEIGHT,
                              LABEL_WIDTH, 30);

    spinBoxHours = new QSpinBox(this);
    spinBoxHours->setGeometry(LABEL_WIDTH + WIDGET_PADDING,
                              WIDGET_PADDING + 50 + 2 * SPINBOX_HEIGHT,
                              SPINBOX_WIDTH, SPINBOX_HEIGHT);

    hoursLabel = new QLabel("hours: ", this);
    hoursLabel->setGeometry(WIDGET_PADDING,
                             WIDGET_PADDING + 50 + 2 * SPINBOX_HEIGHT,
                             LABEL_WIDTH, 30);

    startButton = new QPushButton("start", this);
    startButton->setGeometry(WIDGET_PADDING,
                            2 * WIDGET_PADDING + SPINBOX_HEIGHT + 100,
                            70, 30);

    stopButton = new QPushButton("stop", this);
    stopButton->setGeometry(WIDGET_PADDING + 70,
                            2 * WIDGET_PADDING + SPINBOX_HEIGHT + 100,
                            70, 30);

    lcdSeconds = new QLCDNumber(this);
    lcdSeconds->setGeometry(2 * LCD_SIZE,0,LCD_SIZE,LCD_SIZE);
    lcdSeconds->setDigitCount(2);

    lcdMinutes = new QLCDNumber(this);
    lcdMinutes->setGeometry(LCD_SIZE,0,LCD_SIZE,LCD_SIZE);
    lcdMinutes->setDigitCount(2);

    lcdHours = new QLCDNumber(this);
    lcdHours->setGeometry(0,0,LCD_SIZE,LCD_SIZE);
    lcdHours->setDigitCount(2);

    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartButton);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopButton);
    connect(spinBoxSeconds, &QSpinBox::valueChanged, this, &MainWindow::updateSecond);
    connect(spinBoxMinutes, &QSpinBox::valueChanged, this, &MainWindow::updateMinute);
    connect(spinBoxHours, &QSpinBox::valueChanged, this, &MainWindow::updateHour);

    displayTimer_ = new QTimer(this);
    connect(displayTimer_, &QTimer::timeout, this, &MainWindow::timerDisplayUpdate);
    //mediaPlayer->play();
}

MainWindow::~MainWindow() = default;

void MainWindow::onStartButton()
{
    mediaPlayer->stop();
    seconds_ = spinBoxSeconds->value();
    minutes_ = spinBoxMinutes->value();
    hours_ = spinBoxHours->value();
    lcdSeconds->display(seconds_);
    lcdMinutes->display(minutes_);
    lcdHours->display(hours_);

    totalSeconds_ = hours_ * 60 * 60 + minutes_ * 60 + seconds_;
    qDebug() << "Total seconds: " << totalSeconds_;

    displayTimer_->start(1000);
}

void MainWindow::onStopButton()
{
    mediaPlayer->stop();
}

void MainWindow::updateSecond()
{
    seconds_ = spinBoxSeconds->value();
    qDebug() << "Seconds: " << QString::number(seconds_);
}

void MainWindow::updateMinute()
{
    minutes_ = spinBoxMinutes->value();
    qDebug() << "Minutes: " << QString::number(minutes_);
}

void MainWindow::updateHour()
{
    hours_ = spinBoxHours->value();
}

void MainWindow::timerDisplayUpdate()
{
    totalSeconds_--;

    if(totalSeconds_ == 0)
    {
        displayTimer_->stop();
        mediaPlayer->play();
    }

    hours_ = totalSeconds_ / (60*60);
    minutes_ = totalSeconds_ / 60;
    seconds_ = totalSeconds_ % 60;

    lcdSeconds->display(seconds_);
    lcdMinutes->display(minutes_);
    lcdHours->display(hours_);
}
