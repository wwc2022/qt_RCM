#ifndef CRM_SYSTEM_H
#define CRM_SYSTEM_H

#include <QWidget>
#include<QStackedWidget>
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
#include<QFileDialog>
//
#include <QtCharts>
//
#include <QWidget>
//
#include <QMap>
#include <QDate>
#include <QStringList>
#include <QList>
#include <algorithm>
//

namespace Ui {
class crm_system;
}

class crm_system : public QWidget
{
    Q_OBJECT

public:
    explicit crm_system(QTcpSocket* socket, const QHostAddress& addr, QWidget *parent = nullptr);
    ~crm_system();


protected slots:
    void transfer_station();
private slots:
    void on_customer_manager_clicked();

    void on_deal_manager_clicked();

    void on_customer_add_pushButton_clicked();

    void on_customer_delete_pushButton_clicked();

    void on_trade_add_pushButton_clicked();

    void on_trade_delete_pushButton_clicked();

    void on_pushButton_5_clicked();

    void on_community_add_pushButton_clicked();

    void on_community_delete_pushButton_clicked();

    void on_dowonload_pushButton_clicked();

    void on_customer_dowonload_pushButton_clicked();

    void on_trade_dowonload_pushButton_clicked();

    void on_community_dowonload_pushButton_clicked();

    void on_custome_count_pushButton_clicked();

    void on_community_count_pushButton_clicked();

    void on_trade_count_pushButton_clicked();

private:
    Ui::crm_system *ui;
    //
    QTcpSocket* msocket_2;
    QHostAddress address;
    //
    QJsonObject obj;
    //
    void return_customer_message();
    void return_trade_message();
    void return_community_message();
    //
    void customer_dowonload();
    void trade_dowonload();
    void community_dowonload();
    //
    void count_customer();
    void count_community();
    void count_trade();

    //
    //·ÏµÄ
    void add_customer_message();







};

#endif // CRM_SYSTEM_H
