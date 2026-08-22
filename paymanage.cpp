#include "paymanage.h"
#include "ui_paymanage.h"
#include "ownerpayself.h"
/*********PayManage缴费管理类构造函数********************************************************/
PayManage::PayManage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PayManage)
{
    ui->setupUi(this);

    payModel = new QSqlTableModel(this);
    payModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    payModel->setTable("priceRecord");  //创建数据库连接表“priceRecord”
    payModel->select();
    payModel->setHeaderData(0,Qt::Horizontal,tr("缴费人"));    //设置显示字段
    payModel->setHeaderData(1,Qt::Horizontal,tr("缴费类型"));
    payModel->setHeaderData(2,Qt::Horizontal,tr("缴费金额"));
    payModel->setHeaderData(3,Qt::Horizontal,tr("缴费时间"));
    ui->payTableView->setModel(payModel);   //送入表格显示

    payStatusGroup=new QButtonGroup(this);  //创建单选按键组
    payStatusGroup->addButton(ui->payedRadioButton,0);//添加单选案件
    payStatusGroup->addButton(ui->payRadioButton,1);
    ui->payRadioButton->setChecked(true);   //设置“物业费”按键默认选中
}
/*********PayManage缴费管理类析构函数********************************************************/
PayManage::~PayManage()
{
    delete ui;
}

/*********《槽函数》“查询”按键槽函数********************************************************/
void PayManage::on_squreBtn_clicked()
{
    if(ui->ownerNameLineEdit->text().isEmpty()) //判断“业主姓名”是否为空，为空进入
    {
        if(payStatusGroup->checkedId()== 0) //“车位租金”按键被选中，显示所有车位租金相关数据
        {
            payModel->setFilter("type='车位租金'"); //筛选数据
        }
        else
        {
             payModel->setFilter("type='物业费'");
        }
    }
    else    //判断“业主姓名”不为空
    {
        if(payStatusGroup->checkedId()==0)  //“车位租金”按键被选中
        {
            payModel->setFilter(QString("ownername= '%1'and type='车位租金'")
                                .arg(ui->ownerNameLineEdit->text()));
        }
        else
        {
             payModel->setFilter(QString("ownername= '%1'andtype='物业费'")
                                 .arg(ui->ownerNameLineEdit->text()));
        }
    }
    payModel->select(); //数据查询
    ui->payTableView->setModel(payModel);   //窗口显示

}
/*********《槽函数》“确认支付”按键槽函数********************************************************/
void PayManage::on_payConfirmBtn_clicked()
{

    payModel->database().transaction(); //判断并启动事件
    if(payModel->submitAll())   //提交缓存
    {
        payModel->database().commit();//提交数据库
    }
    else
    {
        payModel->database().rollback();//提交失败则回滚
        QMessageBox::warning(this,tr("tabalModel"),
                             tr("数据库错误:% 1").arg(payModel->lastError().text()));
    }
}
/*********《槽函数》“缴费”按键槽函数********************************************************/
void PayManage::on_pushButton_clicked()
{
    ownerPaySelf *p = new ownerPaySelf; //创建缴费川口对象
    p->show();  //显示窗口
}
