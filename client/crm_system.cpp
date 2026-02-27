#include "crm_system.h"
#include "ui_crm_system.h"

crm_system::crm_system(QTcpSocket* socket, const QHostAddress& addr, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::crm_system),
    msocket_2(socket),
    address(addr)
{
    ui->setupUi(this);
    //
    msocket_2 = new QTcpSocket(this);
    msocket_2->connectToHost("192.168.79.1",9999);
    //
    connect(msocket_2,&QTcpSocket::readyRead,this,&crm_system::transfer_station);
    //
}
crm_system::~crm_system()
{
    delete ui;
}
//废案
void crm_system::on_customer_manager_clicked(){}
void crm_system::on_deal_manager_clicked(){}
// // // // //
//中转站函数
void crm_system::transfer_station()
{
    //读出状态并转到对应函数
    QByteArray data = msocket_2->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    obj = doc.object();
    QString status = obj["status"].toString();
    if(status == "customer_resp") return_customer_message();
    else if(status == "trade_resp") return_trade_message();
    else if(status == "community_resp") return_community_message();
    else if(status == "customer_download") customer_dowonload();
    else if(status == "trade_download") trade_dowonload();
    else if(status == "community_download") community_dowonload();
    else if(status == "count_customer") count_customer();
    else if(status == "count_community") count_community();
    else if(status == "count_trade") count_trade();
}
// // // // //


// // customer页面
//添加用户信息
void crm_system::on_customer_add_pushButton_clicked()
{
    QString status = "customer_add";
    QString name = ui->customer_name_lineEdit->text();
    QString contact = ui->customer_contact_lineEdit->text();
    QString address = ui->customer_address_lineEdit->text();
    QString hobby = ui->customer_hobby_lineEdit->text();
    QString buy = ui->customer_buy_comboBox->currentText();
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue("customer_add");
    customer["name"] = QJsonValue(name);
    customer["contact"] = QJsonValue(contact);
    customer["address"] = QJsonValue(address);
    customer["hobby"] = QJsonValue(hobby);
    customer["buy"] = QJsonValue(buy);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
    }
}
//7、从服务器接收所有的表信息，并将表信息显示在名字为customer_tableWidget的QTableWidget上
void crm_system::return_customer_message()
{

    QJsonArray cus = obj["customer"].toArray();
    ui->customer_tableWidget->clearContents();
    ui->customer_tableWidget->setRowCount(cus.size());
    ui->customer_tableWidget->setColumnCount(5);
    //QTableWidget 需要先调用 setRowCount() 和 setColumnCount() 来创建足够的单元格，
    //然后才能用 setItem() 填充数据。
    for(int i = 0;i<cus.size();++i)
    {
        QJsonObject c = cus[i].toObject();
        ui->customer_tableWidget->setItem(i, 0, new QTableWidgetItem(c["name"].toString()));
        ui->customer_tableWidget->setItem(i, 1, new QTableWidgetItem(c["contact"].toString()));
        ui->customer_tableWidget->setItem(i, 2, new QTableWidgetItem(c["address"].toString()));
        ui->customer_tableWidget->setItem(i, 3, new QTableWidgetItem(c["hobby"].toString()));
        ui->customer_tableWidget->setItem(i, 4, new QTableWidgetItem(c["buy"].toString()));
    }
}
// //删除用户信息
void crm_system::on_customer_delete_pushButton_clicked()
{
    QString status = "customer_delete";
    QString name = ui->customer_name_lineEdit->text();
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    customer["name"] = QJsonValue(name);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        QMessageBox::information(this,"Message","Delete Success!");
    }

}


// //trade页面
//添加购买信息
void crm_system::on_trade_add_pushButton_clicked()
{
    QString status = "trade_add";
    QString name = ui->trade_name_lineEdit->text();
    QString manger = ui->trade_manger_comboBox->currentText();
    QString goode = ui->trade_goode_comboBox->currentText();
    QString num = ui->trade_money_lineEdit->text();
    QString date_buy = ui->trade_dateEdit->date().toString("yyyy-MM-dd");
    QMessageBox::information(this,"date",date_buy);
    //创建QJsonobj1ect
    QJsonObject customer;
    customer["status"] = QJsonValue("trade_add");
    customer["name"] = QJsonValue(name);
    customer["manger"] = QJsonValue(manger);
    customer["goode"] = QJsonValue(goode);
    customer["num"] = QJsonValue(num);
    customer["date_buy"] = QJsonValue(date_buy);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
    }
}
//从服务器接收所有的表信息，并将表信息显示在名字为trade_tableWidget的QTableWidget上
void crm_system::return_trade_message()
{

    QJsonArray cus = obj["trade"].toArray();
    ui->trade_tableWidget->clearContents();
    ui->trade_tableWidget->setRowCount(cus.size());
    ui->trade_tableWidget->setColumnCount(5);
    //QTableWidget 需要先调用 setRowCount() 和 setColumnCount() 来创建足够的单元格，
    //然后才能用 setItem() 填充数据。
    for(int i = 0;i<cus.size();++i)
    {
        QJsonObject c = cus[i].toObject();
        ui->trade_tableWidget->setItem(i, 0, new QTableWidgetItem(c["name"].toString()));
        ui->trade_tableWidget->setItem(i, 1, new QTableWidgetItem(c["manger"].toString()));
        ui->trade_tableWidget->setItem(i, 2, new QTableWidgetItem(c["goode"].toString()));
        ui->trade_tableWidget->setItem(i, 3, new QTableWidgetItem(c["num"].toString()));
        ui->trade_tableWidget->setItem(i, 4, new QTableWidgetItem(c["date_buy"].toString()));
    }
}
//删除购买信息
void crm_system::on_trade_delete_pushButton_clicked()
{
    QString status = "trade_delete";
    QString name = ui->trade_name_lineEdit->text();
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    customer["name"] = QJsonValue(name);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        QMessageBox::information(this,"Message","Delete Success!");
    }
}


// //community页面
//废的
void crm_system::on_pushButton_5_clicked(){}
//添加通信信息
void crm_system::on_community_add_pushButton_clicked()
{
    QString status = "community_add";
    QString manger = ui->community_manger_comboBox->currentText();
    QString name = ui->community_name_lineEdit->text();
    QString date_community = ui->community_dateEdit->date().toString("yyyy-MM-dd");
    QString way = ui->community_way_comboBox->currentText();
    QString context = ui->community_context_lineEdit->text();
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue("community_add");
    customer["name"] = QJsonValue(name);
    customer["manger"] = QJsonValue(manger);
    customer["way"] = QJsonValue(way);
    customer["context"] = QJsonValue(context);
    customer["date_community"] = QJsonValue(date_community);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
    }
}
//
void crm_system::return_community_message()
{
    QJsonArray cus = obj["community"].toArray();
    ui->community_tableWidget->clearContents();
    ui->community_tableWidget->setRowCount(cus.size());
    ui->community_tableWidget->setColumnCount(5);
    //QTableWidget 需要先调用 setRowCount() 和 setColumnCount() 来创建足够的单元格，
    //然后才能用 setItem() 填充数据。
    for(int i = 0;i<cus.size();++i)
    {
        QJsonObject c = cus[i].toObject();
        ui->community_tableWidget->setItem(i, 0, new QTableWidgetItem(c["manger"].toString()));
        ui->community_tableWidget->setItem(i, 1, new QTableWidgetItem(c["name"].toString()));
        ui->community_tableWidget->setItem(i, 2, new QTableWidgetItem(c["way"].toString()));
        ui->community_tableWidget->setItem(i, 3, new QTableWidgetItem(c["date_community"].toString()));
        ui->community_tableWidget->setItem(i, 4, new QTableWidgetItem(c["context"].toString()));
    }
}
//删除通信信息
void crm_system::on_community_delete_pushButton_clicked()
{
    QString status = "community_delete";
    QString name = ui->community_name_lineEdit->text();
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    customer["name"] = QJsonValue(name);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        QMessageBox::information(this,"Message","Delete Success!");
    }
}



// //下载页面
void crm_system::on_dowonload_pushButton_clicked(){}
//发送customer数据要求
void crm_system::on_customer_dowonload_pushButton_clicked()
{
    QString status = "download_customer";
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        //QMessageBox::information(this,"Message","Delete Success!");
    }
}
//发送tarde数据要求
void crm_system::on_trade_dowonload_pushButton_clicked()
{
    QString status = "download_trade";
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        //QMessageBox::information(this,"Message","Delete Success!");
    }
}
//发送comunity数据要求
void crm_system::on_community_dowonload_pushButton_clicked()
{
    QString status = "download_community";
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        //QMessageBox::information(this,"Message","Delete Success!");
    }
}

//下载数据
void crm_system::customer_dowonload()
{
    //选择保存目录
    QString path = QFileDialog::getExistingDirectory(this,"choose save path");
    if (path.isEmpty()) return;
    //保存客户表
    QJsonArray cus = obj["customer"].toArray();
    QFile currentfile(path + "/customers.csv");
    if(currentfile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&currentfile);
        out << "name,contact,address,hobby,buy\n";
        for(int i = 0;i<cus.size();++i)
        {
            QJsonObject c = cus[i].toObject();
            out<<c["name"].toString()<<","
               <<c["contact"].toString()<<","
               <<c["address"].toString()<<","
               <<c["hobby"].toString()<<","
               <<c["buy"].toString()<<"\n";
        }
        currentfile.close();
        QMessageBox::information(this, "Success!", "save to" + path);
    }
    else{QMessageBox::warning(this, "Error!", "Faile!");}
}
void crm_system::trade_dowonload()
{
        //选择保存目录
        QString path = QFileDialog::getExistingDirectory(this,"choose save path");
        if (path.isEmpty()) return;
        //保存客户表
        QJsonArray cus = obj["trade"].toArray();
        QFile currentfile(path + "/trade.csv");
        if(currentfile.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            QTextStream out(&currentfile);
            out << "name,manger,buy,num,date_buy\n";
            for(int i = 0;i<cus.size();++i)
            {
                QJsonObject c = cus[i].toObject();
                out<<c["name"].toString()<<","
                   <<c["manger"].toString()<<","
                   <<c["goode"].toString()<<","
                   <<c["num"].toString()<<","
                   <<c["date_buy"].toString()<<"\n";
            }
            currentfile.close();
            QMessageBox::information(this, "Success!", "save to" + path);
        }
        else{QMessageBox::warning(this, "Error!", "Faile!");}

}
void crm_system::community_dowonload()
{
    //选择保存目录
    QString path = QFileDialog::getExistingDirectory(this,"choose save path");
    if (path.isEmpty()) return;
    //保存客户表
    QJsonArray cus = obj["community"].toArray();
    QFile currentfile(path + "/community.csv");
    if(currentfile.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&currentfile);
        out << "manger,name,way,date_community,context\n";
        for(int i = 0;i<cus.size();++i)
        {
            QJsonObject c = cus[i].toObject();
            out<<c["manger"].toString()<<","
               <<c["name"].toString()<<","
               <<c["way"].toString()<<","
               <<c["date_community"].toString()<<","
               <<c["context"].toString()<<"\n";
        }
        currentfile.close();
        QMessageBox::information(this, "Success!", "save to" + path);
    }
    else{QMessageBox::warning(this, "Error!", "Faile!");}
}


// //客户统计
//发送customer数据要求
void crm_system::on_custome_count_pushButton_clicked()
{
    QString status = "count_customer";
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        //QMessageBox::information(this,"Message","Delete Success!");
    }
}
//制作饼图
void crm_system::count_customer()
{
    QJsonArray cus = obj["customer"].toArray();
    // 统计不同购买意向的数量
    QMap<QString, int> countMap;
    for (int i = 0; i < cus.size(); ++i) {
        QJsonObject c = cus[i].toObject();
        QString buy = c["buy"].toString();
        countMap[buy]++;
       }
       // 创建饼图系列
       QPieSeries *series = new QPieSeries();
       for (auto it = countMap.begin(); it != countMap.end(); ++it)
       {
           series->append(it.key(), it.value());
       }

       // 设置标签显示百分比（保留一位小数）
       for (QPieSlice *slice : series->slices()) {
           slice->setLabelVisible(true);
           slice->setLabel(QString("%1: %2%").arg(slice->label())
                           .arg(100 * slice->percentage(), 0, 'f', 1));
       }
       // 创建图表
       QChart *chart = new QChart();
       chart->addSeries(series);
       chart->setTitle("gooode");
       chart->setAnimationOptions(QChart::SeriesAnimations);

       // 创建独立窗口显示图表
          QChartView *chartView = new QChartView(chart);
          chartView->setRenderHint(QPainter::Antialiasing);
          chartView->resize(700, 500);
          chartView->setWindowTitle("Proportion of goods");
          chartView->show();
}

//发送community数据要求
void crm_system::on_community_count_pushButton_clicked()
{
    QString status = "count_community";
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        //QMessageBox::information(this,"Message","Delete Success!");
    }
}
//柱状图方式统计每个客户经理的发的电子邮件和电话记录、会议记录。
void crm_system::count_community()
{
    QJsonArray community = obj["community"].toArray();

    // 统计：经理 -> 方式 -> 次数
        QMap<QString, QMap<QString, int>> stats;
        for (int i = 0; i < community.size(); ++i) {
            QJsonObject item = community[i].toObject();
            QString manger = item["manger"].toString();
            QString way = item["way"].toString();
            stats[manger][way]++;
        }

        // 获取所有不同的沟通方式
        QStringList ways;
        for (auto it = stats.begin(); it != stats.end(); ++it) {
            for (auto wayIt = it.value().begin(); wayIt != it.value().end(); ++wayIt) {
                if (!ways.contains(wayIt.key()))
                    ways.append(wayIt.key());
            }
        }

        // 为每种方式创建 QBarSet
        QMap<QString, QBarSet*> barSets;
        for (const QString &way : ways) {
            barSets[way] = new QBarSet(way);
        }

        // 获取所有经理名称（x轴类别）
        QStringList managers = stats.keys();

        // 按经理顺序填充每个方式的数据
        for (const QString &manager : managers) {
            const QMap<QString, int> &wayCounts = stats[manager];
            for (const QString &way : ways) {
                int count = wayCounts.value(way, 0);
                barSets[way]->append(count);
            }
        }

        // 创建柱状图系列并添加所有数据集
        QBarSeries *series = new QBarSeries();
        for (auto set : barSets) {
            series->append(set);
        }

        // 创建图表并设置属性
        QChart *chart = new QChart();
        chart->addSeries(series);
        chart->setTitle("manager & way");
        chart->setAnimationOptions(QChart::SeriesAnimations);

        // 设置x轴（经理姓名）
        QBarCategoryAxis *axisX = new QBarCategoryAxis();
        axisX->append(managers);
        chart->addAxis(axisX, Qt::AlignBottom);
        series->attachAxis(axisX);

        // 设置y轴（次数）
        QValueAxis *axisY = new QValueAxis();
        axisY->setTitleText("times");
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisY);

        QChartView *chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        chartView->resize(800, 600);
        chartView->setWindowTitle("count_community");
        chartView->show();
}

//
void crm_system::on_trade_count_pushButton_clicked()
{
    QString status = "count_trade";
    //创建QJsonobject
    QJsonObject customer;
    customer["status"] = QJsonValue(status);
    //
    QJsonDocument doc(customer);
    QByteArray data = doc.toJson();
    //6、tcp发送至服务器
    if(msocket_2->state() == QTcpSocket::ConnectedState)
    {
        msocket_2->write(data);
        //QMessageBox::information(this,"Message","Delete Success!");
    }
}
//
void crm_system::count_trade()
{
    //柱状图方式统计每个客户经理的销售量。-------折线图方式统计每天的销售量。
    QJsonArray trades = obj["trade"].toArray();
    QMap<QString, int> mgr, day;
    for (auto v : trades)
    {
         QJsonObject t = v.toObject();
         mgr[t["manger"].toString()] += t["num"].toString().toInt();
          day[t["date_buy"].toString()] += t["num"].toString().toInt();
    }

        // 柱状图
        QBarSet *set = new QBarSet("Manager");
        QStringList categories;
        for (auto it = mgr.begin(); it != mgr.end(); ++it)
        {
            categories << it.key();
            *set << it.value();
        }
        QBarSeries *series = new QBarSeries;
        series->append(set);
        QChart *chart = new QChart;
        chart->addSeries(series);
        chart->setTitle("Manager sales");
        QBarCategoryAxis *axisX = new QBarCategoryAxis;
        axisX->append(categories);
        chart->addAxis(axisX, Qt::AlignBottom);
        series->attachAxis(axisX);
        QValueAxis *axisY = new QValueAxis;
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisY);
        QChartView *view = new QChartView(chart);
        view->setRenderHint(QPainter::Antialiasing);
        view->resize(600,400);
        view->show();

        // 折线图
        QLineSeries *line = new QLineSeries;
        QStringList days;
        int i=0;
        for (auto it = day.begin(); it != day.end(); ++it) {
            days << it.key();
            line->append(i++, it.value());
        }
        QChart *chart2 = new QChart;
        chart2->addSeries(line);
        chart2->setTitle("Day Sales");
        QBarCategoryAxis *axisX2 = new QBarCategoryAxis;
        axisX2->append(days);
        chart2->addAxis(axisX2, Qt::AlignBottom);
        line->attachAxis(axisX2);
        QValueAxis *axisY2 = new QValueAxis;
        chart2->addAxis(axisY2, Qt::AlignLeft);
        line->attachAxis(axisY2);
        QChartView *view2 = new QChartView(chart2);
        view2->setRenderHint(QPainter::Antialiasing);
        view2->resize(600,400);
        view2->show();

}
