#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
//
#include<QtNetwork>
#include<QTcpServer>
#include<QTcpSocket>
//
#include<QJsonArray>
#include<QJsonDocument>
#include<QJsonObject>
#include<QJsonParseError>
#include<QJsonValue>
//
#include<QDebug>
//
#include<QMessageBox>
//

class crm_system;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    //
    ~MainWindow();

private slots:
    void on_pushButton_clicked();
    //
    void receiver_data();
    
    void on_pushButton_2_clicked();

private:
    Ui::MainWindow *ui;
    //实例化对象
    QTcpSocket* msocket;
    QHostAddress address;
    quint16 port;
    //
    QMessageBox messagebox;
    //
    crm_system* c;
};
#endif // MAINWINDOW_H
