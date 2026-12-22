#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>
#include <QLCDNumber>
#include <QSlider>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void openSerial();
    void onSliderChanged(int value);
    void onReadyRead();

private:
    QSerialPort *port;
    QLCDNumber *lcdNumber;
    QSlider *speedSlider;
    QLabel *statusLabel;
    QListWidget *logList;
    QPushButton *connectBtn;
    QByteArray rxBuffer;
    void addLog(const QString &text);
    void sendCommand(const QByteArray &cmd);

    int currentMotorSpeed = 0;
    void parseFeedback(const QByteArray &line);
};

#endif
