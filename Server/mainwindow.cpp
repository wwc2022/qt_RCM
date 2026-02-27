#include "mainwindow.h"
#include "ui_mainwindow.h"




MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Server");
    //启动数据库
    DB_init("C:/Users/Administrator/Desktop/CRM/Server/CRM.db3");
    //启动服务器
    mserver.listen(QHostAddress::Any,9999);
    //绑定newconnect信号获取客户端
    connect(&mserver,&QTcpServer::newConnection,this,&MainWindow::new_client);
    //
}
// // //
void MainWindow::DB_init(const QString &filename)
{
    //设置数据库驱动并连接
    DB = QSqlDatabase::addDatabase("QSQLITE");
    //设置数据库的保存名称
    DB.setDatabaseName(filename);
    //打开数据库
    DB.open();
    //
    if(!DB.isOpen())//失败
    {
        qDebug() << "数据库打开失败";
         QMessageBox::information(this, "数据库操作","数据库打开失败\n退出！");
         exit(0);
    }
    else qDebug() << "open database success!";
}
//
void MainWindow::Select(const QString &sql)
{

}

void MainWindow::receive_data()
{

}
MainWindow::~MainWindow()
{
    delete ui;
}
// // //
//登录
void MainWindow::receive_login()
{
   //获取数据
    QJsonObject obj = doc.object();
    name =obj["name"].toString();
    password = obj["password"].toString();
    //显示
    ui->textBrowser->append(QString("user:%1,password:%2,status:%3").arg(name).arg(password).arg(status));
    //
    QSqlQuery query;
    query.prepare("SELECT name FROM User WHERE name = ? AND password = ?");
    query.addBindValue(name);
    query.addBindValue(password);
    if (query.exec() && query.next()) {
         msocket->write("Login Success");
    }
    else{
          msocket->write("Login False");
     }
}
//注册
void MainWindow::receive_regist()
{
    //获取数据
     QJsonObject obj = doc.object();
     name =obj["name"].toString();
     password = obj["password"].toString();
    // 1. 创建表（如果不存在）
    QSqlQuery createQuery;
    if (!createQuery.exec("CREATE TABLE IF NOT EXISTS User(name TEXT, password TEXT)")) {
        msocket->write(("Regist False!Database error: " + createQuery.lastError().text()).toUtf8());
        return;
    }

    // 2. 检查用户是否已存在
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT name FROM User WHERE name = ?");
    checkQuery.addBindValue(name);

    if (!checkQuery.exec()) {
        msocket->write("Regist False");
        return;
    }

    if (checkQuery.next()) {
        msocket->write("Regist False");
        return;
    }

    // 3. 插入新用户
    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO User (name, password) VALUES (?, ?)");
    insertQuery.addBindValue(name);
    insertQuery.addBindValue(password);

    if (insertQuery.exec())
    {
        msocket->write("Regist Success");
    }
    else
    {
        msocket->write("Regist False");
        return;
    }
}
// // //

//添加用户信息
void MainWindow::customer_add()
{
    //获取数据
     QJsonObject obj = doc.object();
     name =obj["name"].toString();
     QString contact =obj["contact"].toString();
     QString address =obj["address"].toString();
     QString hobby = obj["hobby"].toString();
     QString buy =obj["buy"].toString();
     //显示
     ui->textBrowser->append(QString("user:%1,concat:%2,address:%3,hobby:%4,buy:%5").arg(name).arg(contact).arg(address).arg(hobby).arg(buy));
     // 1. 创建表（如果不存在）
     QSqlQuery createQuery;
     if (!createQuery.exec("CREATE TABLE IF NOT EXISTS Customer(name TEXT, contact TEXT , address TEXT , hobby TEXT , buy TEXT )")) {
         msocket->write(("Regist False!Database error: " + createQuery.lastError().text()).toUtf8());
         return;
     }
     //2.插入客户信息
     QSqlQuery insertQuery;
     insertQuery.prepare("INSERT INTO Customer (name, contact , address , hobby   , buy  ) VALUES (?, ? ,? ,? ,?)");
     insertQuery.addBindValue(name);
     insertQuery.addBindValue(contact);
     insertQuery.addBindValue(address);
     insertQuery.addBindValue(hobby);
     insertQuery.addBindValue(buy);

     if (insertQuery.exec())
     {
         qDebug()<<"add customer Success";
     }
     else
     {
         qDebug()<<"add customer False";
     }
     //返回全部客户信息
     return_customers();
}
//删除用户信息
void MainWindow::customer_delete()
{
    //获取数据
    QJsonObject obj = doc.object();
    name = obj["name"].toString();
    status = obj["status"].toString();
    //显示操作
    ui->textBrowser->append(QString("user:%1,status:%2").arg(name).arg(status));
    //删除用户
    QSqlQuery deleteQuery;
    deleteQuery.prepare("delete from Customer where name = ? ;");
    deleteQuery.addBindValue(name);
    //
    if(deleteQuery.exec()){qDebug()<<"delete Sucess!";}
    else{qDebug()<<"delete Sucess!";}
    ////返回全部客户信息
    return_customers();
}

// // // // //
//添加购买信息
void MainWindow::trade_add()
{
    //获取数据
     QJsonObject obj = doc.object();
     name =obj["name"].toString();
     QString manger = obj["manger"].toString();
     QString goode =obj["goode"].toString();
     QString num = obj["num"].toString();
     QString date_buy =obj["date_buy"].toString();
     //显示
     ui->textBrowser->append(QString("user:%1,concat:%2,goode:%3,num:%4,date_buy:%5，status:%6").arg(name).arg(manger).arg(goode).arg(num).arg(date_buy).arg(status));
     // 1. 创建表（如果不存在）
     QSqlQuery createQuery;
     if (!createQuery.exec("CREATE TABLE IF NOT EXISTS Trade (name TEXT, manger TEXT , goode TEXT , num TEXT , date_buy TEXT )"))
     {
         msocket->write(("Regist False!Database error: " + createQuery.lastError().text()).toUtf8());
         return;
     }
     //2.插入购买信息
     QSqlQuery insertQuery;
     insertQuery.prepare("INSERT INTO Trade (name, manger , goode , num , date_buy  ) VALUES (?, ? ,? ,? ,?); ");
     insertQuery.addBindValue(name);
     insertQuery.addBindValue(manger);
     insertQuery.addBindValue(goode);
     insertQuery.addBindValue(num);
     insertQuery.addBindValue(date_buy);

     if (insertQuery.exec()){qDebug()<<"add trade Success"; }
     else{qDebug()<<"add trade False";}
     //返回全部客户信息
     return_trade();
}
//删除购买信息
void MainWindow::trade_delete()
{
    //获取数据
    QJsonObject obj = doc.object();
    name = obj["name"].toString();
    status = obj["status"].toString();
    //显示操作
    ui->textBrowser->append(QString("user:%1,status:%2").arg(name).arg(status));
    //删除记录
    QSqlQuery deleteQuery;
    deleteQuery.prepare("delete from Trade where name = ? ;");
    deleteQuery.addBindValue(name);
    //
    if(deleteQuery.exec()){qDebug()<<"delete Sucess!";}
    else{qDebug()<<"delete Sucess!";}
    //返回购买信息
    return_trade();
}

//添加交流信息
void MainWindow::community_add()
{
    //获取数据
     QJsonObject obj = doc.object();
     name =obj["name"].toString();
     QString manger = obj["manger"].toString();
     QString date_community =obj["date_community"].toString();
     QString way = obj["way"].toString();
     QString context =obj["context"].toString();
     //显示
     ui->textBrowser->append(QString("manger:%1,name:%2,way:%3,date_community:%4,context:%5，status:%6").arg(manger).arg(name).arg(way).arg(date_community).arg(context).arg(status));
     // 1. 创建表（如果不存在）
     QSqlQuery createQuery;
     if (!createQuery.exec("CREATE TABLE IF NOT EXISTS Community (manger TEXT, name TEXT , way TEXT , date_community TEXT , context TEXT )"))
     {
         msocket->write(("Regist False!Database error: " + createQuery.lastError().text()).toUtf8());
         return;
     }
     //2.插入购买信息
     QSqlQuery insertQuery;
     insertQuery.prepare("INSERT INTO Community (manger , name  , way , date_community , context  ) VALUES (?, ? ,? ,? ,?); ");
     insertQuery.addBindValue(manger);
     insertQuery.addBindValue(name);
     insertQuery.addBindValue(way);
     insertQuery.addBindValue(date_community);
     insertQuery.addBindValue(context);

     if (insertQuery.exec()){qDebug()<<"add trade Success"; }
     else{qDebug()<<"add trade False";}
     //返回全部客户信息
     return_community();
}
//删除交流信息
void MainWindow::community_delete()
{
    //获取数据
    QJsonObject obj = doc.object();
    name = obj["name"].toString();
    status = obj["status"].toString();
    //显示操作
    ui->textBrowser->append(QString("user:%1,status:%2").arg(name).arg(status));
    //删除记录
    QSqlQuery deleteQuery;
    deleteQuery.prepare("delete from Community where name = ? ;");
    deleteQuery.addBindValue(name);
    //
    if(deleteQuery.exec()){qDebug()<<"delete Sucess!";}
    else{qDebug()<<"delete Sucess!";}
    //返回购买信息
    return_community();
}


// // //
void MainWindow::switch_status()
{
    //获取信号发送者
    QTcpSocket* msocket = dynamic_cast<QTcpSocket*>(sender());
    //读取数据
    data = msocket->readAll();
    //解析Json
    doc = QJsonDocument::fromJson(data);
    //获取数据
    QJsonObject obj = doc.object();
    name =obj["name"].toString();
    status = obj["status"].toString();
    //显示
    ui->textBrowser->append(QString("user:%1,status:%2").arg(name).arg(status));
    //
    if(status == "login")receive_login();
    else if(status == "regist" ) receive_regist();
    else if(status == "customer_add")customer_add();
    else if(status == "customer_delete") customer_delete();
    else if(status == "trade_add") trade_add();
    else if(status == "trade_delete")trade_delete();
    else if(status == "community_add")community_add();
    else if(status == "community_delete")community_delete();
    else if(status == "download_customer")download_customers();
    else if(status == "download_trade")download_trade();
    else if(status == "download_community")download_community();
    else if(status == "count_customer")download_customers();
    else if(status == "count_community")download_community();
    else if(status == "count_trade")download_trade();
    else msocket->write("illegal status!");
}
//返回全部客户信息，然后用socket送回客户端
void MainWindow::return_customers()
{
    QSqlQuery selectQuery("select * from Customer;");
    QJsonArray customer;
    while(selectQuery.next())
    {
        QJsonObject c;
        c["name"] = selectQuery.value(0).toString();
        c["contact"] = selectQuery.value(1).toString();
        c["address"] = selectQuery.value(2).toString();
        c["hobby"] = selectQuery.value(3).toString();
        c["buy"] = selectQuery.value(4).toString();
        customer.append(c);
    }
    //
    QJsonObject customer_resp;
    customer_resp["status"] = "customer_resp";
    customer_resp["customer"] = customer;
    QJsonDocument Customer_resp(customer_resp);
    msocket->write(Customer_resp.toJson());
}
void MainWindow::return_trade()
{
    QSqlQuery selectQuery("select * from Trade;");
    QJsonArray trade;
    while(selectQuery.next())
    {
        QJsonObject c;
        c["name"] = selectQuery.value(0).toString();
        c["manger"] = selectQuery.value(1).toString();
        c["goode"] = selectQuery.value(2).toString();
        c["num"] = selectQuery.value(3).toString();
        c["date_buy"] = selectQuery.value(4).toString();
        trade.append(c);
    }
    //
    QJsonObject trade_resp;
    trade_resp["status"] = "trade_resp";
    trade_resp["trade"] = trade;
    QJsonDocument Customer_resp(trade_resp);
    msocket->write(Customer_resp.toJson());
}
void MainWindow::return_community()
{

    QSqlQuery selectQuery("select * from Community;");
    QJsonArray community;
    while(selectQuery.next())
    {
        QJsonObject c;
        c["manger"] = selectQuery.value(0).toString();
        c["name"] = selectQuery.value(1).toString();
        c["way"] = selectQuery.value(2).toString();
        c["date_community"] = selectQuery.value(3).toString();
        c["context"] = selectQuery.value(4).toString();
        community.append(c);
    }
    //
    QJsonObject trade_resp;
    trade_resp["status"] = "community_resp";
    trade_resp["community"] = community;
    QJsonDocument community_resp(trade_resp);
    msocket->write(community_resp.toJson());
}
//下载
void MainWindow::download_customers()
{
    QSqlQuery selectQuery("select * from Customer;");
    QJsonArray customer;
    while(selectQuery.next())
    {
        QJsonObject c;
        c["name"] = selectQuery.value(0).toString();
        c["contact"] = selectQuery.value(1).toString();
        c["address"] = selectQuery.value(2).toString();
        c["hobby"] = selectQuery.value(3).toString();
        c["buy"] = selectQuery.value(4).toString();
        customer.append(c);
    }
    //
    QJsonObject customer_resp;
    if(status == "count_customer")customer_resp["status"] = "count_customer";
    else if(status == "download_customer") customer_resp["status"] = "customer_download";
    customer_resp["customer"] = customer;
    QJsonDocument Customer_resp(customer_resp);
    msocket->write(Customer_resp.toJson());
}
//
void MainWindow::download_trade()
{
    QSqlQuery selectQuery("select * from Trade;");
    QJsonArray trade;
    while(selectQuery.next())
    {
        QJsonObject c;
        c["name"] = selectQuery.value(0).toString();
        c["manger"] = selectQuery.value(1).toString();
        c["goode"] = selectQuery.value(2).toString();
        c["num"] = selectQuery.value(3).toString();
        c["date_buy"] = selectQuery.value(4).toString();
        trade.append(c);
    }
    //
    QJsonObject trade_resp;
    if(status == "count_trade")trade_resp["status"] = "count_trade";
    else if(status == "download_trade") trade_resp["status"] = "trade_download";
    trade_resp["trade"] = trade;
    QJsonDocument Customer_resp(trade_resp);
    msocket->write(Customer_resp.toJson());
}
//
void MainWindow::download_community()
{
    QSqlQuery selectQuery("select * from Community;");
    QJsonArray community;
    while(selectQuery.next())
    {
        QJsonObject c;
        c["manger"] = selectQuery.value(0).toString();
        c["name"] = selectQuery.value(1).toString();
        c["way"] = selectQuery.value(2).toString();
        c["date_community"] = selectQuery.value(3).toString();
        c["context"] = selectQuery.value(4).toString();
        community.append(c);
    }
    //
    QJsonObject trade_resp;
    if(status == "count_community")trade_resp["status"] = "count_community";
    else if(status == "download_community") trade_resp["status"] = "customer_download";
    trade_resp["community"] = community;
    QJsonDocument community_resp(trade_resp);
    msocket->write(community_resp.toJson());
}



// // // // //
void MainWindow::new_client()
{
    //通过函数nextPendingConnection()获取
    msocket = mserver.nextPendingConnection();
    //向客户端发消息
    msocket->write("connect success！");
    //读取客户端发送消息内容
    connect(msocket,&QTcpSocket::readyRead,this,&MainWindow::switch_status);

}
