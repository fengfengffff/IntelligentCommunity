#include "workermanage.h"
#include "ui_workermanage.h"

/*********:WorkerManage类构造函数***********************************/
WorkerManage::WorkerManage(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::WorkerManage)
{
    ui->setupUi(this);
    ui->toolBar->setIconSize(QSize(50,50)); //设置工具栏图标的大小


    lable=new QLabel;           //新建标签对象赋值给指针
    setCentralWidget(lable);    //设置该指针为窗口中心部件

    //该标签用于在主窗口显示一个图片，但实际运行不起来....................................................问题是？？
    QImage *img=new QImage;                     //创建图像编辑对象的一个指针
    img->load("/image/show.png");               //载入本地图像文件
    lable->clear();                             //清空标签
    lable->setPixmap(QPixmap::fromImage(*img)); //先转换图片为像素图，然后加载图像到Label标签
    lable->show();                              //显示标签


    workerTableView=new QTableView;     //新建表格视图对象赋值给指针
    setCentralWidget(workerTableView);  //设置表格视图为中心部件

    workerModel=new QSqlTableModel(this);                           //创建表格模型对象的一个指针，指向默认数据库
    workerModel->setEditStrategy(QSqlTableModel::OnManualSubmit);   //设置SQL表格模型编辑策略：数据改变先缓存，直到调用提交

    //owner=new SetOwner;
    //setCentralWidget(owner);

    workerManageStatus=0;   //标定1，表示第一次进入系统
    connect(ui->showOwnerAct, SIGNAL(triggered()), this, SLOT(showOwnerSlot()));    //“业主查询”按键的“点击信号”与业主查询槽函数连接
    connect(ui->addOwnerAct, SIGNAL(triggered()), this, SLOT(addOwnerSlot()));      //“成员登记”按键的“点击信号”与成员登记槽函数连接
    connect(ui->alterOwnerAct,SIGNAL(triggered(bool)),this,SLOT(alterOwnerSlot())); //“业主修改”按键的“点击信号”与业主修改槽函数连接
    connect(ui->delOwnerAct, SIGNAL(triggered()), this, SLOT(delOwnerSlot()));      //“删除业主”按键的“点击信号”与删除业主槽函数连接
    connect(ui->addHouseAct, SIGNAL(triggered()), this, SLOT(addHouseSlot()));      //“房产登记”按键的“点击信号”与房产等级槽函数连接

    connect(ui->showCarStationAct, SIGNAL(triggered()), this, SLOT(showCarStationSlot()));  //“查看车位信息”按键的“点击信息”与查看车位信息槽函数连接
    connect(ui->addCarStationAct,SIGNAL(triggered()),this,SLOT(addCarStationSlot()));       //“录入车位信息”按键的“点击信息”与录入车位信息槽函数连接
    connect(ui->alterCarStationAct,SIGNAL(triggered()),this,SLOT(alterCarStationSlot()));   //“修改车位信息”按键的“点击信息”与修改车位信息槽函数连接
    connect(ui->delCarStationAct,SIGNAL(triggered()),this,SLOT(delCarStationSlot()));       //“删除车位信息”按键的“点击信息”与删除车位信息槽函数连接
    connect(ui->carStationRenAct, SIGNAL(triggered()), this, SLOT(carStationRentActSlot()));
    //connect(ui->houseInfoAct, SIGNAL(triggered()), this, SLOT(houseInfoSlot()));

    connect(ui->priceManageAct, SIGNAL(triggered()), this, SLOT(priceManageSlot()));//“价格维护”按键的“点击信息”与价格维护槽函数连接
    connect(ui->payInfoAct, SIGNAL(triggered()), this, SLOT(payInfoSlot()));        //“缴费查询”按键的“点击信息”与缴费查询槽函数连接
    connect(ui->payAct, SIGNAL(triggered()), this, SLOT(paySlot()));                //“缴费”按键的“点击信息”与缴费槽函数连接

    connect(ui->issueShowAct,SIGNAL(triggered(bool)),this,SLOT(issueShowSlot()));    //“故障查询”按键的“点击信息”与故障查询槽函数连接
    connect(ui->issueRepairAct,SIGNAL(triggered(bool)),this,SLOT(issueRepairSlot()));//“故障维修”按键的“点击信息”与故障维修槽函数连接


    connect(ui->freeAct, SIGNAL(triggered()), this, SLOT(freeSlot()));              //“请假”按键的“点击信息”与请假槽函数连接
    connect(ui->freeConfirmAct, SIGNAL(triggered()), this, SLOT(freeConfirmSlot()));//“销假”按键的“点击信息”与销假槽函数连接
    connect(ui->attendAct, SIGNAL(triggered()), this, SLOT(attendSlot()));          //“月度出勤”按键的“点击信息”与月度出勤槽函数连接

    //connect(this,SIGNAL(EmitWorkerChanged()),this,SLOT(refreshTableViewSlot()));
    //connect(workerInfo,SIGNAL(EmitWorkerChanged()),this,SLOT(refreshTableViewSlot()));


}

WorkerManage::~WorkerManage()
{
    delete ui;
}
/*********《槽函数》业主查询函数***********************************/
void WorkerManage::showOwnerSlot()
{
    workerManageStatus=1;   //标定1，业主查询动作已经完成
    workerModel->setTable("houseowner");                        //设置查询的表格为"houseowner"

    workerModel->setHeaderData(0,Qt::Horizontal,tr("业主姓名"));//设置显示的0号字段，最左边位置
    workerModel->setHeaderData(1,Qt::Horizontal,tr("业主密码"));
    workerModel->setHeaderData(2,Qt::Horizontal,tr("地址"));
    workerModel->setHeaderData(3,Qt::Horizontal,tr("电话"));
    workerModel->select();                                      //进行数据查询
    workerTableView->setModel(workerModel);                     //数据显示
}
/*********《槽函数》业主信息登记函数***********************************/
void WorkerManage::addOwnerSlot()
{
    if(workerManageStatus==1)   //如果已经查询过业主信息，则允许登记成员
    {
        ownerInfo=new OwnerInfo;//创建业主信息登记对象
        ownerInfo->show();      //显示登记界面
    }
}
/*********《槽函数》业主修改函数***********************************/
void WorkerManage::alterOwnerSlot()
{
    if(workerManageStatus==1)//如果已经查询过业主信息，则允许修改成员
    {
        alterCurRow();       //修改当前行数据
    }
}
/*********《槽函数》删除业主函数***********************************/
void WorkerManage::delOwnerSlot()
{
    if(workerManageStatus==1)//如果已经查询过业主信息，则允许删除成员
    {
        delCurRow();         //删除当前行数据
    }
}
/*********《槽函数》房产登记函数***********************************/
void WorkerManage::addHouseSlot()
{
    houseInfo=new HouseInfo;    //创建房产信息对象
    houseInfo->show();          //显示房产登记界面
}
/*********《槽函数》查看车位信息函数***********************************/
void WorkerManage::showCarStationSlot()
{
    workerManageStatus=2;   //标定2，表示已经查询过车位信息

    workerModel->setTable("carstation");                        //设置查询的表格为"carstation"
    workerModel->select();                                      //进行数据查询
    workerModel->setHeaderData(0,Qt::Horizontal,tr("车位号"));  //设置显示的0号字段，最左边位置
    workerModel->setHeaderData(1,Qt::Horizontal,tr("地上/地下"));
    workerModel->setHeaderData(2,Qt::Horizontal,tr("大/小"));
    workerModel->setHeaderData(3,Qt::Horizontal,tr("能否充电"));
    workerModel->setHeaderData(4,Qt::Horizontal,tr("所属业主"));
    workerModel->setHeaderData(5,Qt::Horizontal,tr("缴费状态"));
    workerTableView->setModel(workerModel);
}

/*********《槽函数》录入车位信息********************************/
void WorkerManage::addCarStationSlot()
{
    if(workerManageStatus==2)   //如果已经查看过车位信息
    {
        carStationInfo=new CarStationInfo;  //创建添加车位信息对象
        carStationInfo->show(); //显示窗口
    }
}
/*********《槽函数》删除车位信息********************************/
void WorkerManage::delCarStationSlot()
{
    if(workerManageStatus==2)   //如果已经查看过车位信息
    {
        delCurRow();    //删除当前行车位信息
    }
}
/*********《槽函数》修改车位信息********************************/
void WorkerManage::alterCarStationSlot()
{
    if(workerManageStatus==2)   //如果已经查看过车位信息
    {
         alterCurRow();//修改当前行
    }
}
/*********《槽函数》车位出租信息函数***********************************/
void WorkerManage::carStationRentActSlot()
{
    if(workerManageStatus == 2) //如果车位信息已经查询显示过了
    {
        workerModel->setTable("carstation");         //设置查询的表格为"carstation"
        workerModel->setFilter("ownername is null ");//设置过滤器，如果"ownername"字段为空，说明没人租，则显示
        workerModel->select();                       //数据查询
        workerTableView->setModel(workerModel);      //显示出局
    }
}

/*********《槽函数》价格维护函数***********************************/
void WorkerManage::priceManageSlot()
{
    pricemanage=new PriceManage;    //创建价格维护对象
    pricemanage->show();            //显示
}
/*********《槽函数》缴费查询函数***********************************/
void WorkerManage::payInfoSlot()
{
    workerModel->setTable("priceRecord");   //设置查询的表格为"priceRecord"
    workerModel->select();
    workerModel->setHeaderData(0,Qt::Horizontal,tr("缴费人"));
    workerModel->setHeaderData(1,Qt::Horizontal,tr("缴费类型"));
    workerModel->setHeaderData(2,Qt::Horizontal,tr("缴费金额"));
    workerModel->setHeaderData(3,Qt::Horizontal,tr("缴费时间"));
    workerTableView->setModel(workerModel);
}
/*********《槽函数》缴费函数***********************************/
void WorkerManage::paySlot()
{
    paymanage=new PayManage;
    paymanage->show();
}
/*********《槽函数》故障查询函数********************************/
void WorkerManage::issueShowSlot()
{
    workerManageStatus=3;   //标记3，表示已查询过故障信息
    workerModel->setTable("errorinfo"); //设置查询的表格为"errorinfo"
    workerModel->select();
    workerModel->setHeaderData(0,Qt::Horizontal,tr("故障编号"));
    workerModel->setHeaderData(1,Qt::Horizontal,tr("报修人"));
    workerModel->setHeaderData(2,Qt::Horizontal,tr("故障信息"));
    workerModel->setHeaderData(3,Qt::Horizontal,tr("报修时间"));
    workerModel->setHeaderData(4,Qt::Horizontal,tr("报修状态"));
    workerModel->setHeaderData(5,Qt::Horizontal,tr("处理时间"));
    workerTableView->setModel(workerModel);
}
/*********《槽函数》故障维修函数********************************/
void WorkerManage::issueRepairSlot()
{
    if(workerManageStatus==3)//如果已经查询了故障信息
    {
        alterCurRow();  //修改当前行
    }
}
/*********《槽函数》请假函数********************************/
void WorkerManage::freeSlot()
{
    workerManageStatus=4;   //标记4，表示已经创建请假
    workFree=new WorkerFree;//创建请假对象
    workFree->show();       //显示
}
/*********《槽函数》请假审批函数********************************/
void WorkerManage::freeConfirmSlot()
{
    if(workerManageStatus==4)   //如果已创建请假
    {
        QString name = this->windowTitle();
        workerModel->setTable("workerattend");
        workerModel->setFilter(QString("worknum= '%1'and freeact ='未销假'").arg(name));
        setTableHead(); //设置SQL表格模型字段并显示
    }
}
/*********《槽函数》月度出勤函数********************************/
void WorkerManage::attendSlot()
{
    workerManageStatus=5;//标记5，表示已查看月度出勤
    QString name = this->windowTitle();

    workerModel->setTable("workerattend");
    workerModel->setFilter(QString("workernum= '%1'").arg(name));
    setTableHead(); //设置SQL表格模型字段并显示
}
/*********《槽函数》刷新视图函数，未使用************************/
void WorkerManage::refreshTableViewSlot()
{

}

/*********删除当前行数据函数***********************************/
void WorkerManage::delCurRow()
{  
    int curRow=workerTableView->currentIndex().row();   //获取当前鼠标行
    workerModel->removeRow(curRow);                     //删除当前行
    int ok=QMessageBox::warning(this,tr("删除当前信息") //显示警告信息窗口
                                ,tr("你确定删除此信息吗？"),QMessageBox::Yes,QMessageBox::No);
    if(ok==QMessageBox::No)       //如果点击“No”按键
    {
        workerModel->revertAll(); //恢复数据
    }
    else                          //如果点击“Yes”按键
    {
        workerModel->submitAll(); //提交数据
    }
}
/*********修改当前行数据函数***********************************/
void WorkerManage::alterCurRow()
{
    workerModel->database().transaction();  //启动并判断是否支持事务
    if(workerModel->submitAll())            //提交所有数据到缓存
    {
        workerModel->database().commit();   //正式提交数据到数据库
    }
    else    //提交失败
    {
        workerModel->database().rollback();//数据回滚
        //创建警告信息窗口，并输出信息
        QMessageBox::warning(this,tr("tabalModel"),
                             tr("数据库错误:% 1").arg(workerModel->lastError().text()));
    }
}
/*********设置表格模型的字段函数***********************************/
void WorkerManage::setTableHead()
{
    workerModel->setHeaderData(0,Qt::Horizontal,tr("员工账号"));
    workerModel->setHeaderData(1,Qt::Horizontal,tr("请假/出勤"));
    workerModel->setHeaderData(2,Qt::Horizontal,tr("请假/出勤时间"));
    workerModel->setHeaderData(3,Qt::Horizontal,tr("请假理由"));
    workerModel->setHeaderData(4,Qt::Horizontal,tr("是否销假"));
    workerModel->setHeaderData(5,Qt::Horizontal,tr("销假时间"));
    workerModel->setHeaderData(6,Qt::Horizontal,tr("是否批准"));
    workerModel->select();
    workerTableView->setModel(workerModel);
}
