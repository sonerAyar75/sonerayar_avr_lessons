#include "mainwindow.h"
#include <QSerialPortInfo>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDebug>
#include <QLCDNumber>
#include <QPushButton>
#include <QSlider>
#include <QListWidget>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), port(nullptr) {
    // Programmatic UI - NO ui_mainwindow.h needed
    resize(400, 300);
    
    QVBoxLayout *layout = new QVBoxLayout;
    lcdNumber = new QLCDNumber;
    lcdNumber->setStyleSheet("QLCDNumber { color: gray; background: black; }");
    lcdNumber->setDigitCount(4);
    lcdNumber->display("000");

    speedSlider = new QSlider(Qt::Horizontal); 
    speedSlider->setRange(-255, 255); speedSlider->setValue(0); 
    speedSlider->setTickInterval(50); speedSlider->setTickPosition(QSlider::TicksBothSides);
    
    logList = new QListWidget;
    statusLabel = new QLabel("Ready - Connect first");
    
    QPushButton *connectBtn = new QPushButton("Connect");
    QPushButton *stopBtn = new QPushButton("STOP");
    
    layout->addWidget(lcdNumber);
    layout->addWidget(speedSlider);
    layout->addWidget(connectBtn);
    layout->addWidget(stopBtn);
    layout->addWidget(statusLabel);
    layout->addWidget(logList);
    
    QWidget *central = new QWidget; central->setLayout(layout);
    setCentralWidget(central);
    
    // Connections
    connect(connectBtn, &QPushButton::clicked, this, &MainWindow::openSerial);
    connect(speedSlider, &QSlider::valueChanged, this, &MainWindow::onSliderChanged);
    connect(stopBtn, &QPushButton::clicked, [this](){ speedSlider->setValue(0); });
}

MainWindow::~MainWindow() {}

void MainWindow::openSerial() {
    port = new QSerialPort(this);
    port->setBaudRate(250000);
    port->setDataBits(QSerialPort::Data8);
    port->setParity(QSerialPort::NoParity);
    port->setStopBits(QSerialPort::OneStop);
    
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        if (info.description().contains("Arduino") || info.portName().contains("COM")) {
            port->setPortName(info.portName());
            if (port->open(QIODevice::ReadWrite)) {
                connect(port, &QSerialPort::readyRead, this, &MainWindow::onReadyRead);
                statusLabel->setText("Connected: " + info.portName());
                logList->addItem("Connected: " + info.portName());
                break;
            }
        }
    }
}

void MainWindow::onSliderChanged(int value) {
    int speed = abs(value);
    char dir = (value > 0) ? 'F' : (value < 0) ? 'R' : 'S';
    QByteArray cmd;
    if (value == 0) cmd = "S\n";
    else cmd = QByteArray(1, dir) + QString("%1").arg(speed, 3, 10, QChar('0')).toUtf8() + '\n';
    sendCommand(cmd);

    lcdNumber->display(QString("%1").arg(speed));

    if (value > 0) lcdNumber->setStyleSheet("QLCDNumber { color: green; background: green; }");
    else if (value < 0) lcdNumber->setStyleSheet("QLCDNumber { color: red; background: red; }");
    else lcdNumber->setStyleSheet("QLCDNumber { color: gray; background: black; }");

    statusLabel->setText(QString("PWM: %1%2").arg(dir).arg(speed));

}

void MainWindow::sendCommand(const QByteArray &cmd) {
    if (port && port->isOpen()) {
        port->write(cmd);
        logList->addItem("Sent: " + cmd.trimmed());
    }
}

/*
void MainWindow::onReadyRead() {
    if (port) logList->addItem("RX: " + port->readAll());
}
*/

void MainWindow::onReadyRead() {
    if (!port) return;
    QByteArray data = port->readAll();
    parseFeedback(data);
}

void MainWindow::parseFeedback(const QByteArray &data) {
    QString str = QString::fromUtf8(data);
    if (str.startsWith("FB:")) {
        QString speedStr = str.mid(3,3).trimmed();  // "FB:150" → "150"
        currentMotorSpeed = speedStr.toInt();

        // UPDATE LCD TO ACTUAL MOTOR SPEED
        lcdNumber->display(QString("%1").arg(currentMotorSpeed));
        //updateLcdColor(currentMotorSpeed ? (currentMotorSpeed > 0 ? 1 : -1) : 0);

        // Log only feedback occasionally
        logList->addItem(QString("Motor: %1 PWM").arg(currentMotorSpeed));
    }
}

