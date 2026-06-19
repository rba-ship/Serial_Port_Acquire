#ifndef MAINWINDOWG_H
#define MAINWINDOWG_H

#include <QMainWindow>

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
    void on_pushButton_clicked();
    void onCalculateButtonClicked();

private:
    Ui::MainWindowg *ui;
};
#endif // MAINWINDOWG_H
