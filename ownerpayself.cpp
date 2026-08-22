// ============================================================
// 文件：ownerpayself.cpp
// 功能：业主自助缴费模块
// ============================================================

#include "ownerpayself.h"
#include "ui_ownerpayself.h"

#include <QRegularExpression>          // Qt 6 推荐的正则表达式
#include <QRegularExpressionValidator> // Qt 6 推荐的验证器
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>

// ============================================================
// 构造函数 - 初始化界面和验证器
// ============================================================
ownerPaySelf::ownerPaySelf(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ownerPaySelf)
{
    ui->setupUi(this);

    // --------------------------------------------------------
    // 1. 设置输入验证器：只允许输入数字
    //    使用 QRegularExpressionValidator 替代 QRegExpValidator
    // --------------------------------------------------------
    QRegularExpression regx("[0-9]+$");
    QValidator* validator = new QRegularExpressionValidator(regx, this);
    ui->lineEdit->setValidator(validator);

    // --------------------------------------------------------
    // 2. 显示当前时间
    // --------------------------------------------------------
    QDateTime currentTime = QDateTime::currentDateTime();
    QString timeStr = currentTime.toString("yyyy-MM-dd hh:mm:ss");
    qDebug() << "缴费窗口初始化成功，当前时间：" << timeStr;
}

// ============================================================
// 析构函数 - 释放资源
// ============================================================
ownerPaySelf::~ownerPaySelf()
{
    delete ui;
}

// ============================================================
// "确认缴费"按钮槽函数
// ============================================================
void ownerPaySelf::on_pushButton_clicked()
{
    // --------------------------------------------------------
    // 1. 获取并验证用户输入
    // --------------------------------------------------------
    QString strValue = ui->lineEdit->text().trimmed();
    if (strValue.isEmpty()) {
        QMessageBox::warning(this, tr("提示"), tr("请输入缴费金额！"));
        ui->lineEdit->setFocus();
        return;
    }

    // 验证金额是否为有效数字
    bool ok;
    double amount = strValue.toDouble(&ok);
    if (!ok || amount <= 0) {
        QMessageBox::warning(this, tr("提示"), tr("请输入有效的金额！"));
        ui->lineEdit->clear();
        ui->lineEdit->setFocus();
        return;
    }

    QString strType = ui->comboBox->currentText();
    QString ownerName = ui->lineEdit_2->text().trimmed();

    // 检查业主姓名是否为空
    if (ownerName.isEmpty()) {
        QMessageBox::warning(this, tr("提示"), tr("请先输入业主姓名！"));
        ui->lineEdit_2->setFocus();
        return;
    }

    // --------------------------------------------------------
    // 2. 使用 QSqlTableModel 保存缴费记录
    // --------------------------------------------------------
    QSqlTableModel *tableModel = new QSqlTableModel(this);
    tableModel->setTable("priceRecord");

    if (!tableModel->select()) {
        QMessageBox::critical(this, tr("错误"),
                              tr("数据库查询失败：") + tableModel->lastError().text());
        delete tableModel;
        return;
    }

    // --------------------------------------------------------
    // 3. 构建缴费记录
    // --------------------------------------------------------
    QSqlRecord record = tableModel->record();
    record.setValue("ownername", ownerName);
    record.setValue("type", strType);
    record.setValue("price", strValue);

    QDateTime time = QDateTime::currentDateTime();
    QString strTime = time.toString("yyyy-MM-dd hh:mm:ss");
    record.setValue("time", strTime);

    // --------------------------------------------------------
    // 4. 插入记录到数据库
    // --------------------------------------------------------
    if (!tableModel->insertRecord(-1, record)) {
        QMessageBox::critical(this, tr("错误"),
                              tr("插入记录失败：") + tableModel->lastError().text());
        delete tableModel;
        return;
    }

    // --------------------------------------------------------
    // 5. 提交数据到数据库
    // --------------------------------------------------------
    bool submitSuccess = tableModel->submitAll();

    if (submitSuccess) {
        bool updateSuccess = updateState(ui->comboBox->currentIndex());

        if (updateSuccess) {
            QMessageBox::information(this, tr("提示"), tr("缴费成功！"));
            ui->lineEdit->clear();
            qDebug() << "缴费成功：" << ownerName << strType << strValue << strTime;
        } else {
            tableModel->revertAll();
            QMessageBox::warning(this, tr("提示"),
                                 tr("缴费记录已保存，但状态更新失败，请检查！"));
        }
    } else {
        tableModel->revertAll();
        QMessageBox::critical(this, tr("错误"),
                              tr("保存失败：") + tableModel->lastError().text());
    }

    delete tableModel;
}

// ============================================================
// "返回"按钮槽函数
// ============================================================
void ownerPaySelf::on_pushButton_2_clicked()
{
    this->close();
}

// ============================================================
// 更新缴费状态
// ============================================================
bool ownerPaySelf::updateState(int nType)
{
    QString ownerName = ui->lineEdit_2->text().trimmed();
    if (ownerName.isEmpty()) {
        qDebug() << "更新状态失败：业主姓名为空";
        return false;
    }

    if (0 == nType) {
        // 车位费缴费
        QSqlQuery query;
        query.prepare("UPDATE carstation SET paystate = '已缴费' WHERE ownername = :ownerName");
        query.bindValue(":ownerName", ownerName);

        if (!query.exec()) {
            qDebug() << "更新车位状态失败：" << query.lastError().text();
            QMessageBox::critical(this, tr("错误"),
                                  tr("更新车位状态失败：") + query.lastError().text());
            return false;
        }

        if (query.numRowsAffected() == 0) {
            qDebug() << "未找到对应的车位记录：" << ownerName;
            QMessageBox::warning(this, tr("提示"),
                                 tr("未找到业主 '%1' 的车位记录！").arg(ownerName));
            return false;
        }

        qDebug() << "车位缴费状态更新成功，业主：" << ownerName;
        return true;
    } else {
        qDebug() << "物业费缴费功能待实现";
        return false;
    }
}

// ============================================================
// 【扩展功能】获取当前业主的欠费信息
// ============================================================
double ownerPaySelf::getOwnerArrears(const QString &ownerName)
{
    QSqlQuery query;
    query.prepare("SELECT SUM(price) FROM priceRecord WHERE ownername = :ownerName AND status = '未缴费'");
    query.bindValue(":ownerName", ownerName);

    if (query.exec() && query.next()) {
        return query.value(0).toDouble();
    }
    return 0.0;
}

// ============================================================
// 【扩展功能】检查是否已缴费
// ============================================================
bool ownerPaySelf::hasPaid(const QString &ownerName, const QString &type)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM priceRecord WHERE ownername = :ownerName AND type = :type AND time >= date('now', 'start of month')");
    query.bindValue(":ownerName", ownerName);
    query.bindValue(":type", type);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}