#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "crm_system.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),c(nullptr)
{
    ui->setupUi(this);
    //
    this->setWindowTitle("CRM Login System");
    ui->lineEdit_2->setEchoMode(QLineEdit::Password);
    //
    //
    msocket = new QTcpSocket(this);
    msocket->connectToHost("192.168.79.1",9999);
    //
   connect(msocket,&QTcpSocket::readyRead,this,&MainWindow::receiver_data);
   //

}

MainWindow::~MainWindow()
{
    delete ui;
    delete c;
}


void MainWindow::on_pushButton_clicked()
{
    QString name = ui->lineEdit->text();
    QString password = ui->lineEdit_2->text();
    //创建QJsonobject
    QJsonObject user;
    user["name"] = QJsonValue(name);
    user["password"] = QJsonValue(password);
    user["status"] = QJsonValue("login");

    /*
    //创建QJsonArray
    QJsonArray login;
    login.append("login");
    //3、讲数组添加到对象
    user["status"] = login;
    */

    //4、创建QJsonDocument
    QJsonDocument doc(user);
    /*
    //5、转换为字符串
    QString L = doc.toJson(QJsonDocument::Indented);
    */
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket->state() == QTcpSocket::ConnectedState)
    {
        msocket->write(data);
        ui->pushButton->setText("Login ing.....");
    }  
}


//7.tcp接收服务器的消息,查看消息是Success 还是 False
void MainWindow::receiver_data()
{
    QString re;
    //读取数据
    QString data = QString::fromUtf8(msocket->readAll());
    //根据结果反馈
    if(data == "Regist False") {re = "User had exists!";QMessageBox::information(this,"RCM System",re);}
    else if(data == "Regist Success"){re = "Regist Success!";QMessageBox::information(this,"RCM System",re);}
    else if(data == "Login False"){re = "User is not exists!";QMessageBox::information(this,"RCM System",re);}
    else if(data == "Login Success")//成功关闭的登陆界面
    {re = "Welcome!";QMessageBox::information(this,"RCM System",re);this->close();c = new crm_system(msocket,msocket->peerAddress());c->show();}

}


void MainWindow::on_pushButton_2_clicked()
{
    QString name = ui->lineEdit->text();
    QString password = ui->lineEdit_2->text();
    //创建QJsonobject
    QJsonObject user;
    user["name"] = QJsonValue(name);
    user["password"] = QJsonValue(password);
    user["status"] = QJsonValue("regist");
    //4、创建QJsonDocument
    QJsonDocument doc(user);
   //
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket->state() == QTcpSocket::ConnectedState)
    {
        msocket->write(data);
        ui->pushButton_2->setText("Registing.....");
    }
}

