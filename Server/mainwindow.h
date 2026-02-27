#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
//
#include<QtNetwork>
#include<QTcpServer>
#include<QTcpSocket>
#include<QByteArray>
#include<QJsonDocument>
//
#include<QHostAddress>
//
#include<QSqlDatabase>
#include<QSqlQuery>
#include <QSqlError>
//
#include<QMessageBox>
#include<QStandardItemModel>
#include<QDebug>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    //
    void DB_init(const QString& filename);
    void Select(const QString& sql);

public slots:
     void receive_data();
      //
     void new_client();
     void switch_status();
     void receive_login();
     void receive_regist();
     //
     void customer_add();
     void customer_delete();
     void return_customers();
     //
     void trade_add();
     void return_trade();
     void trade_delete();
     //
     void community_add();
     void community_delete();
     void return_community();
private:
    Ui::MainWindow *ui;
   //
    QByteArray data;
    QJsonDocument doc;

    //
    QString name;
    QString password;
    QString status;
    //
    QTcpServer mserver;//实例化服务器
    QTcpSocket* msocket;//实例化客户端
    //
    QSqlDatabase DB;//实例化数据库对象
    QStandardItemModel* model;//模型保存数据
    QString sql;






    void download_customers();
    void download_trade();
    void download_community();
};
#endif // MAINWINDOW_H
