#include "mainwindowg.h"
#include "./ui_mainwindowg.h"
#include <QDebug>
#include <QSerialPortInfo>

MainWindowg::MainWindowg(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindowg)
{
    ui->setupUi(this);
    m_serial = new QSerialPort(this);
    connect(m_serial, &QSerialPort::readyRead, this, &MainWindowg::onSerialReadyRead);
    scanAndShowPorts();
    ui->baudComboBox->clear();

    // 塞入常用波特率：参数1是界面显示的字符串，参数2是藏在后台的真值(QSerialPort的枚举或整数)
    ui->baudComboBox->addItem("9600 bps",   QSerialPort::Baud9600);
    ui->baudComboBox->addItem("19200 bps",  QSerialPort::Baud19200);
    ui->baudComboBox->addItem("38400 bps",  QSerialPort::Baud38400);
    ui->baudComboBox->addItem("57600 bps",  QSerialPort::Baud57600);
    ui->baudComboBox->addItem("115200 bps", QSerialPort::Baud115200);
    //ui->baudComboBox->addItem("460800 bps", QSerialPort::Baud460800);
    //ui->baudComboBox->addItem("921600 bps", QSerialPort::Baud921600); // 高速采集常用

    // 默认让它选中 115200 这一项（索引从 0 开始算，115200 在第 4 个）
    ui->baudComboBox->setCurrentIndex(4);
}

MainWindowg::~MainWindowg()
{
    delete ui;
}



void MainWindowg::on_RefreshCom_clicked()
{
    scanAndShowPorts();
}

void MainWindowg::scanAndShowPorts()
{
    // 1. 极其重要：先清空下拉菜单！否则每次刷新，旧的选项还会叠加在里面
    ui->PortComboBox->clear();

    // 2. 调动系统雷达，抓取当前所有在线的物理串口
    QList<QSerialPortInfo> availablePorts = QSerialPortInfo::availablePorts();

    // 3. 遍历这些串口，把它们打扮漂亮后塞进 QComboBox
    for (const QSerialPortInfo &info : availablePorts) {

        // 拼接一个让人容易看懂的名字
        // 比如系统名是 "ttyUSB0"，描述是 "USB Serial"，拼出来就是 "ttyUSB0 (USB Serial)"
        QString displayName = info.portName();
        if (!info.description().isEmpty()) {
            displayName += " (" + info.description() + ")";
        }

        // 4. 塞入下拉框：
        // 参数1 (displayName)：给用户看的漂亮文本
        // 参数2 (info.portName())：偷偷绑在后台的真实设备名（如 "ttyUSB0"）
        ui->PortComboBox->addItem(displayName, info.portName());
    }

    // 5. 防御性边缘处理：如果用户什么硬件都没插，列表是空的，给个友好提示
    if (ui->PortComboBox->count() == 0) {
        ui->PortComboBox->addItem("未检测到任何串口设备");
        ui->openPortBtn->setEnabled(false); // 顺手把“打开串口”按钮禁用掉，没设备开个锤子
    } else {
        ui->openPortBtn->setEnabled(true);  // 有设备，恢复打开按钮
    }

    qDebug() << "串口雷达扫描完毕，当前可用数量：" << ui->PortComboBox->count();
}
void MainWindowg::on_openPortBtn_clicked()
{
    if (!m_serial->isOpen()) {

        // 1. 设置之前扫描到的端口名字（如 "ttyUSB0"）
        QString realPortName = ui->PortComboBox->currentData().toString();
        m_serial->setPortName(realPortName);

        // 2. 【核心】提取用户选中的波特率
        // currentData() 取出的是后台的 QVariant 类型，转成 int，再强转成 QSerialPort::BaudRate 枚举
        QSerialPort::BaudRate selectedBaud = static_cast<QSerialPort::BaudRate>(ui->baudComboBox->currentData().toInt());

        // 3. 把波特率喂给串口对象
        m_serial->setBaudRate(selectedBaud);

        // 4. 固定设置其他基本参数（也可以依样画葫芦做成下拉菜单）
        m_serial->setDataBits(QSerialPort::Data8);
        m_serial->setParity(QSerialPort::NoParity);
        m_serial->setStopBits(QSerialPort::OneStop);
        m_serial->setFlowControl(QSerialPort::NoFlowControl);

        // 5. 开启硬件
        if (m_serial->open(QIODevice::ReadWrite)) {
            qDebug() << "串口开启成功！当前波特率：" << m_serial->baudRate();
            ui->openPortBtn->setText("关闭串口");
            ui->serialSettingGroupBox->setEnabled(false); // 整个配置区锁定
        } else {
            qDebug() << "打开失败：" << m_serial->errorString();
        }
    } else {
        // 关闭串口逻辑...
        m_serial->close();
        ui->openPortBtn->setText("打开串口");
        ui->serialSettingGroupBox->setEnabled(true);  // 配置区解锁
    }
}

// 🟢 在 mainwindowg.cpp 的最下方添加这个函数的具体实现
void MainWindowg::onSerialReadyRead()
{
    // 1. 一口气把硬件缓冲区里现有的全部数据捞出来
    QByteArray rawData = m_serial->readAll();

    if (rawData.isEmpty()) return;

    qDebug() << "【收到数据啦！】字节数：" << rawData.size();
    qDebug() << "【原始十六进制】：" << rawData.toHex(' '); // 用空格隔开打印出来

    // 2. 将原始字节流转换为可读的字符串（假设下位机发的是标准的 UTF-8 或 ASCII 文本）
    QString receivedStr = QString::fromUtf8(rawData);


    // 3. 将光标移动到文本框的最末尾（防止用户鼠标乱点导致数据插错地方）
    ui->recvTextEdit->moveCursor(QTextCursor::End);

    // 4. 将新收到的文本安全地插入到大屏幕上，并且自动滚屏
    ui->recvTextEdit->insertPlainText(receivedStr);
}


