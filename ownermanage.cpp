#include "ownermanage.h"
#include "ui_ownermanage.h"
#include "ownerpayself.h"
#include "issueassessment.h"

/********业主管理类OwnerManage构造函数************************************************/
OwnerManage::OwnerManage(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::OwnerManage)
{
    ui->setupUi(this);
    ui->toolBar->setIconSize(QSize(50,50)); //设置工具栏图标大小
    ownerTableView=new QTableView;          //创建一个文本编辑器
    //textEdit=new QPlainTextEdit;    
    setCentralWidget(ownerTableView);       //设置文本编辑器为中心部件

    //问题？业主窗口，有没有必要显示业主的详细信息，单独建一个表.............................？
    ownerModel=new QSqlTableModel(this);    //创建SQL表格模型
    ownerQueryModel = new QSqlQueryModel;   //创建SQL查询模型
    ownerModel->setTable("owner");          //设置连接数据表“owner”
    ownerModel->setEditStrategy(QSqlTableModel::OnManualSubmit);    //设置编辑模式
    ownerModel->removeColumns(5,5);/*?*/
}
/********业主管理类OwnerManage析构函数************************************************/
OwnerManage::~OwnerManage()
{
    delete ui;
}
/********《槽函数》“车位申请”按键执行函数*******************************************/
void OwnerManage::on_applyCarStationAct_triggered()
{
    applyCarStation=new ApplyCarStation;    //创建车位申请窗口对象
    applyCarStation->show();                //显示对象
}
/********《槽函数》“车位查看”按键执行函数*******************************************/
void OwnerManage::on_showcCarStationAct_triggered()
{
    ownerModel->setTable("carstation");     //设置连接数据表“carstation”
    //获取当前业主名
    QString strFilter = QString("ownername = '%1'").arg(this->windowTitle().trimmed());
    qDebug() << "strFilter:" << strFilter;  //输出业主名信息
    ownerModel->setFilter(strFilter);       //设置过滤器
    ownerModel->select();                   //数据库查询
    ownerModel->setHeaderData(0,Qt::Horizontal,tr("车位号"));  //设置字段名，0为最左边位置
    ownerModel->setHeaderData(1,Qt::Horizontal,tr("地上/地下"));
    ownerModel->setHeaderData(2,Qt::Horizontal,tr("大/小"));
    ownerModel->setHeaderData(3,Qt::Horizontal,tr("能否充电"));
    ownerModel->setHeaderData(4,Qt::Horizontal,tr("所属业主"));
    ownerModel->setHeaderData(5,Qt::Horizontal,tr("缴费状态"));
    ownerTableView->setModel(ownerModel);
}
/********《槽函数》“缴费查询”按键执行函数*******************************************/
void OwnerManage::on_payShowAct_triggered()
{
    ownerModel->setTable("priceRecord");
    QString strFilter = QString("ownername = '%1'").arg(this->windowTitle().trimmed());
    ownerModel->setFilter(strFilter);
    ownerModel->select();

    ownerModel->setHeaderData(0,Qt::Horizontal,tr("缴费人"));
    ownerModel->setHeaderData(1,Qt::Horizontal,tr("缴费类型"));
    ownerModel->setHeaderData(2,Qt::Horizontal,tr("缴费金额"));
    ownerModel->setHeaderData(3,Qt::Horizontal,tr("缴费时间"));
    ownerTableView->setModel(ownerModel);
}
/********《槽函数》“自助缴费”按键执行函数*******************************************/
void OwnerManage::on_payAct_triggered()
{
    pPay = new ownerPaySelf();              //创建自助缴费窗口对象
    QString strOwner = this->windowTitle(); //获取业主名
    pPay->setWindowTitle(strOwner);         //设置窗口标题为业主名
    pPay->show();       //窗口显示
}
/********《槽函数》“故障报修”按键执行函数*******************************************/
void OwnerManage::on_issueReportAct_triggered()
{
    issue=new IssueInfo;                                //创建故障报修窗口对象
    issue->setUserName(this->windowTitle().trimmed());  //设置业主名为当前登录名
    issue->show();      //窗口显示
}
/********《槽函数》“维修进度”按键执行函数*******************************************/
void OwnerManage::on_issueProcessAct_triggered()
{
    ownerState = 2; //标识2，标识业主已查看维修进度
    QString strSql = QString("owner = '%1'").arg(this->windowTitle().trimmed());
    ownerModel->setTable("errorinfo");                          //设置连接数据表“errorinfo”
    ownerModel->setFilter(strSql);                              //设置过滤器
    ownerModel->select();                                       //数据查询
    ownerModel->setHeaderData(0,Qt::Horizontal,tr("序号"));     //设置字段，0为最左边
    ownerModel->setHeaderData(1,Qt::Horizontal,tr("申请人"));
    ownerModel->setHeaderData(2,Qt::Horizontal,tr("故障描述"));
    ownerModel->setHeaderData(3,Qt::Horizontal,tr("申请时间"));
    ownerModel->setHeaderData(4,Qt::Horizontal,tr("维修进度"));
    ownerModel->setHeaderData(4,Qt::Horizontal,tr("维修评价"));
    ownerTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);//设置编辑模式
    ownerTableView->setModel(ownerModel);                               //显示数据表
}
/********《槽函数》“维修评价”按键执行函数*******************************************/
void OwnerManage::on_issueEvaluateAct_triggered()
{
    if(2 ==  ownerState)                                //业主已查看维修进度
    {
        int n = ownerTableView->currentIndex().row();   //获取当前指向的行索引
        //获取当前行errornum字段数据
        QString strInfo = ownerModel->record(n).value("errornum").toString();
        p = new issueAssessment(this);  //创建用户评价对象
        p->setMessageIndex(strInfo);    //传递行索引
        p->exec();                      //设置窗口为模态对话框

    }
    ownerModel->select();   //数据查询
}



