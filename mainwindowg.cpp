#include "mainwindowg.h"
#include "./ui_mainwindowg.h"
#include <QDebug>

MainWindowg::MainWindowg(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindowg)
{
    ui->setupUi(this);
   //connect(ui->pushButton, &QPushButton::clicked, this, &MainWindowg::on_pushButton_clicked);
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindowg::onCalculateButtonClicked);
}

MainWindowg::~MainWindowg()
{
    delete ui;
}

void MainWindowg::on_pushButton_clicked()
{
    qDebug() << "通过显式 connect 连接的按钮被点击了！";
}

void MainWindowg::onCalculateButtonClicked()
{
    // 1. 读取输入框的数据 (QString)
    QString inputText = ui->lineEdit->text();

    // 2. 将字符串转换为浮点数 (double)，并用一个布尔值检查用户输入的是不是合法数字
    bool isConversionOk = false;
    double inputValue = inputText.toDouble(&isConversionOk);

    if (isConversionOk) {
        // 3. 进行你的运算（比如：把输入的值乘以 2，或者做更复杂的自适应滤波、信号处理算法）
        double resultValue = inputValue * 2.0 * 3.1415926;
        double resultValue2 = inputValue * inputValue * 3.1415926;

        // 4. 将计算结果转回字符串，并显示在另一个 LineEdit 控件上
        // QString::number(value, 'f', 2) 表示保留两位小数
        ui->lineEdit_2->setText(QString::number(resultValue, 'f', 5));
        ui->lineEdit_3->setText(QString::number(resultValue2, 'f', 5));


        qDebug() << "计算成功，结果是：" << resultValue;
        qDebug() << "计算成功，结果是：" << resultValue2;
    }
    else {
        // 如果用户输入的不是数字（比如输入了字母或留空），进行错误提示
        ui->lineEdit->setText("请输入有效数字！");
        qDebug() << "输入数据非法，无法转换！";
    }
}
