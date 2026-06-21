#ifndef MAINWINDOWG_H
#define MAINWINDOWG_H

#include <QMainWindow>
#include <QSerialPort>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindowg;
}
QT_END_NAMESPACE

class MainWindowg : public QMainWindow
{
    Q_OBJECT

public:
    MainWindowg(QWidget *parent = nullptr);
    ~MainWindowg();

private slots:
    void scanAndShowPorts();

    void on_RefreshCom_clicked();

    void on_openPortBtn_clicked();
    void onSerialReadyRead();

private:
    Ui::MainWindowg *ui;
    QSerialPort *m_serial;
};
#endif // MAINWINDOWG_H
