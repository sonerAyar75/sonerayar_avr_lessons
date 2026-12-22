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
    
    connectBtn = new QPushButton("Connect");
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
    connect(stopBtn, &QPushButton::clicked, this, [this](){
        speedSlider->setValue(0);
        sendCommand("S\n");  // always send: valueChanged is not emitted if the slider is already 0
    });
}

MainWindow::~MainWindow() {}

void MainWindow::addLog(const QString &text) {
    logList->addItem(text);
    while (logList->count() > 500) delete logList->takeItem(0);  // feedback arrives 10 times/s
    logList->scrollToBottom();
}

void MainWindow::openSerial() {
    // Second click: stop the motor and disconnect
    if (port && port->isOpen()) {
        speedSlider->setValue(0);
        sendCommand("S\n");
        port->waitForBytesWritten(100);
        port->close();
        connectBtn->setText("Connect");
        statusLabel->setText("Disconnected");
        addLog("Disconnected");
        return;
    }

    if (!port) {
        port = new QSerialPort(this);
        connect(port, &QSerialPort::readyRead, this, &MainWindow::onReadyRead);
    }
    port->setBaudRate(250000);
    port->setDataBits(QSerialPort::Data8);
    port->setParity(QSerialPort::NoParity);
    port->setStopBits(QSerialPort::OneStop);
    rxBuffer.clear();

    // Arduino ports first, then the other COM ports
    QList<QSerialPortInfo> candidates;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts()) {
        if (info.description().contains("Arduino")) candidates.prepend(info);
        else if (info.portName().contains("COM")) candidates.append(info);
    }

    for (const QSerialPortInfo &info : candidates) {
        port->setPort(info);
        if (port->open(QIODevice::ReadWrite)) {
            connectBtn->setText("Disconnect");
            statusLabel->setText("Connected: " + info.portName());
            addLog("Connected: " + info.portName());
            return;
        }
        addLog(info.portName() + ": " + port->errorString());
    }
    statusLabel->setText(candidates.isEmpty() ? "No serial port found" : "Could not open any port");
}

void MainWindow::onSliderChanged(int value) {
    int speed = abs(value);
    char dir = (value > 0) ? 'F' : (value < 0) ? 'R' : 'S';
    QByteArray cmd;
    if (value == 0) cmd = "S\n";
    else cmd = QByteArray(1, dir) + QString("%1").arg(speed, 3, 10, QChar('0')).toUtf8() + '\n';
    sendCommand(cmd);

    lcdNumber->display(QString("%1").arg(speed));

    if (value > 0) lcdNumber->setStyleSheet("QLCDNumber { color: lime; background: black; }");
    else if (value < 0) lcdNumber->setStyleSheet("QLCDNumber { color: red; background: black; }");
    else lcdNumber->setStyleSheet("QLCDNumber { color: gray; background: black; }");

    statusLabel->setText(QString("PWM: %1%2").arg(dir).arg(speed));

}

void MainWindow::sendCommand(const QByteArray &cmd) {
    if (port && port->isOpen()) {
        port->write(cmd);
        addLog("Sent: " + QString::fromLatin1(cmd.trimmed()));
    }
}

void MainWindow::onReadyRead() {
    if (!port) return;
    // A message can arrive in pieces ("FB:1" + "50\n"): collect bytes, process complete lines
    rxBuffer += port->readAll();
    int end;
    while ((end = rxBuffer.indexOf('\n')) >= 0) {
        parseFeedback(rxBuffer.left(end).trimmed());
        rxBuffer.remove(0, end + 1);
    }
    if (rxBuffer.size() > 256) rxBuffer.clear();  // no line end: wrong baud rate or other device
}

void MainWindow::parseFeedback(const QByteArray &line) {
    if (!line.startsWith("FB:")) return;
    bool ok = false;
    int speed = line.mid(3).toInt(&ok);  // "FB:150" -> 150
    if (!ok) return;
    currentMotorSpeed = speed;

    // UPDATE LCD TO ACTUAL MOTOR SPEED
    lcdNumber->display(QString::number(currentMotorSpeed));
    addLog(QString("Motor: %1 PWM").arg(currentMotorSpeed));
}
