#include <QSqlQuery>
#include <QMessageBox>
#include "managermanage.h"
#include "ui_managermanage.h"
#include "initsystem.h"
#include "workerinfo.h"

/*********ManagerManage类构造函数***********************************/
ManagerManage::ManagerManage(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ManagerManage)
{
    ui->setupUi(this);

    /*------创建菜单栏-------*/
    createActions();//创建"人事管理"菜单栏的下拉菜单项
    createMenus();  //创建菜单目录，把下拉菜单项加入到对应菜单中
    /*------创建工具栏-------*/
    createToolBars();//创建工具栏，并添加相应的工具
    /*------创建中心部件-----*/
    tableView=new QTableView;   //创建一个文本编辑器
    //textEdit=new QPlainTextEdit;   
    setCentralWidget(tableView);//设置文本编辑器为窗口中心部件
    /*------配置数据库------*/
    model=new QSqlTableModel(this);//设置表格模型实现与数据库交互
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);//编辑策略

    status=0;   //初始状态为0
}
/*********ManagerManage类析构函数***********************************/
ManagerManage::~ManagerManage()
{
    delete ui;
}
/*********创建菜单栏的菜单项*****************************************/
void ManagerManage::createActions()
{
     //“查看人员”菜单项
     //创建菜单项，并设置它的显示图标、标题和父窗口
     showWorkerAct=new QAction(QIcon(":/image/show.png"), tr("查看人员"), this);
     //为该菜单项添加快捷按键
     //addWorkerAct->setShortcuts(QKeySequence::Add);
     //设置状态栏提示信息
     showWorkerAct->setStatusTip(tr("查看员工"));
     //创建信号与槽，按键触发时，发送信号，启动槽函数showWorkerSlot()
     connect(showWorkerAct, SIGNAL(triggered()), this, SLOT(showWorkerSlot()));

     //“添加人员”菜单项
     addWorkerAct=new QAction(QIcon(":/image/add.png"), tr("添加人员"), this);
     //addWorkerAct->setShortcuts(QKeySequence::Add);
     addWorkerAct->setStatusTip(tr("添加员工"));
     connect(addWorkerAct, SIGNAL(triggered()), this, SLOT(addWorkerSlot()));

     //“修改人员”菜单项
     alterWorkerAct=new QAction(QIcon(":/image/free.png"), tr("修改人员"), this);
     //addWorkerAct->setShortcuts(QKeySequence::Add);
     alterWorkerAct->setStatusTip(tr("修改员工"));
     connect(alterWorkerAct, SIGNAL(triggered()), this, SLOT(alterWorkerSlot()));

     //“删除人员”菜单项
     delWorkerAct=new QAction(QIcon(":/image/del.png"), tr("删除人员"), this);
     //delWorkerAct->setShortcuts(QKeySequence::Del);
     delWorkerAct->setStatusTip(tr("删除员工"));
     connect(delWorkerAct, SIGNAL(triggered()), this, SLOT(delWorkerSlot()));

     //“员工请假”菜单项
     freeApproveAct=new QAction(QIcon(":/image/free1.png"), tr("员工请假"), this);
     //freeApproveAct->setShortcuts(QKeySequence::Add);
     freeApproveAct->setStatusTip(tr("请假审批"));
     connect(freeApproveAct, SIGNAL(triggered()), this, SLOT(freeWorkerSlot()));

     //“请假审批”菜单项
     freeConfirmAct=new QAction(QIcon(":/image/confirm2.png"), tr("请假审批"), this);
     //freeApproveAct->setShortcuts(QKeySequence::Add);
     freeConfirmAct->setStatusTip(tr("请假审批"));
     connect(freeConfirmAct, SIGNAL(triggered()), this, SLOT(freeConfirmSlot()));

     //“查看出勤”菜单项
     queryrAttendAct=new QAction(QIcon(":/image/attend1.png"), tr("查看出勤"), this);
     //queryAttendAct->setShortcuts(QKeySequence::Add);
     queryrAttendAct->setStatusTip(tr("查看出勤"));
     connect(queryrAttendAct, SIGNAL(triggered()), this, SLOT(attendWorkerSlot()));

     /*
     //参数设置
     setParameterAct=new QAction(QIcon(":/image/attend.png"), tr("参数设置"), this);
     //queryAttendAct->setShortcuts(QKeySequence::Add);
     setParameterAct->setStatusTip(tr("设置系统参数"));
     connect(setParameterAct, SIGNAL(triggered()), this, SLOT(initSystemSlot()));
    */
     //“系统初始化”菜单项
     initSystemAct=new QAction(QIcon(":/image/attend.png"), tr("系统初始化"), this);
     //queryAttendAct->setShortcuts(QKeySequence::Add);
     initSystemAct->setStatusTip(tr("系统初始化"));
     connect(initSystemAct, SIGNAL(triggered()), this, SLOT(initSystemSlot()));

}
/*********创建工具栏*********************************************/
void ManagerManage::createToolBars()
{
     //创建“人事管理”工具栏，并添加工具栏项
     workerManageToolBar=addToolBar(tr("人事管理")); //创建工具栏
     workerManageToolBar->addAction(showWorkerAct); //添加“查看人员”项
     workerManageToolBar->addAction(addWorkerAct);  //添加“添加人员”项
     workerManageToolBar->addAction(alterWorkerAct);//添加“修改人员”项
     workerManageToolBar->addAction(delWorkerAct);  //添加“删除人员”项
     workerManageToolBar->addSeparator();  //添加1个分割器
     workerManageToolBar->addSeparator();  //添加1个分割器
     workerManageToolBar->addAction(freeApproveAct); //添加“员工请假”项
     workerManageToolBar->addAction(freeConfirmAct); //添加“请假审批”项
     workerManageToolBar->addAction(queryrAttendAct);//添加“查看出勤”项
     workerManageToolBar->setIconSize(QSize(50,50)); //设置图标尺寸

     //创建“系统参数”工具栏，并添加工具栏项
     systemParameterToolBar=addToolBar(tr("系统参数"));//创建工具栏
     //systemParameterToolBar->addAction(setParameterAct);
     systemParameterToolBar->addAction(initSystemAct);//添加“系统初始化”项
     systemParameterToolBar->setIconSize(QSize(50,50));//设置图标尺寸

}

/*********创建菜单栏*********************************************/
void ManagerManage::createMenus()
{
     //创建“人事管理”菜单栏，并添加菜单项
     workerManageMenu=menuBar()->addMenu(tr("人事管理"));//创建菜单栏
     //workerManageMenu->setGeometry(QRect(0, 0, 400, 24));//设置形状尺寸
     //workerManageMenu->setFixedSize(200,50);//设置宽度和高度
     workerManageMenu->addAction(showWorkerAct);  //添加“查看人员”项
     workerManageMenu->addAction(addWorkerAct);   //添加“添加人员”项
     workerManageMenu->addAction(alterWorkerAct); //添加“修改人员”项
     workerManageMenu->addAction(delWorkerAct);   //添加“删除人员”项
     workerManageMenu->addSeparator();//添加1个分割器
     workerManageMenu->addAction(freeApproveAct); //添加“员工请假”项
     workerManageMenu->addAction(freeConfirmAct); //添加“请假审批”项
     workerManageMenu->addAction(queryrAttendAct);//添加“查看出勤”项

     //创建“系统参数”菜单栏，并添加菜单项
     systemParameterMenu=menuBar()->addMenu(tr("系统参数"));//创建菜单栏
     //systemParameterMenu->addAction(setParameterAct);
     systemParameterMenu->addAction(initSystemAct);//添加“系统初始化”项
}
/*********《槽函数》测试函数*********************************************/
void ManagerManage::test()
{ }
/*********《槽函数》“查看人员”菜单项的槽函数****************************/
void ManagerManage::showWorkerSlot()
{
    status=1;
    model->setTable("worker");  //指定编辑的数据表为"worker"
    model->select();            //启动查询
    //设置显示标头，0位(最左边)，水平排列，字段为“物业人员”
    model->setHeaderData(0,Qt::Horizontal,tr("物业人员"));
    model->setHeaderData(1,Qt::Horizontal,tr("密码"));
    model->setHeaderData(2,Qt::Horizontal,tr("电话"));
    model->setHeaderData(3,Qt::Horizontal,tr("是否管理员"));
    tableView->setModel(model);//将模型显示出来
}
/*********《槽函数》“添加人员”菜单项的槽函数****************************/
void ManagerManage::addWorkerSlot()
{
    if(status==1)//如果已经查看过员工信息表，则允许新加新人员
    {
        /**进行员工信息的添加，这里使用自定义的窗口类WorkerInfo，会生成   *
         * 一个添加窗口，在窗口中进行数据的录入和数据库信息的更新操作。   *
         * 详细实现，请参考“workerinfo.cpp”文件的WorkerInfo类构造函数  *
         * 的实现。*****************************************************/
        workerInfo=new WorkerInfo;//定义员工信息添加类指针
        workerInfo->show();       //显示员工信息添加窗口
    }
}
/*********《槽函数》“修改人员”菜单项的槽函数****************************/
void ManagerManage::alterWorkerSlot()
{
   if(status==1)//如果已经查看过员工信息表
    {
       model->database().transaction(); //启动并判断事务是否支持
       if(model->submitAll())           //将模型中的数据向数据库提交
       {
           model->database().commit();  //正式提交数据
       }
       else                             //如果提交失败
       {
           model->database().rollback();//回滚数据，并输出警告窗口
           QMessageBox::warning(this,tr("tabalModel"),
                             tr("数据库错误:%1").arg(model->lastError().text()));
       }
   }
}

/*********《槽函数》“删除人员”菜单项的槽函数****************************/
void ManagerManage::delWorkerSlot()
{
    if(status==1)//如果已经查看过员工信息表
    {

        int curRow=tableView->currentIndex().row(); //获取当前鼠标位置所在的行
        model->removeRow(curRow);                   //删除当前行
        //新建警告对话框，提示确认删除信息，并添加YES和NO两个按键
        int ok=QMessageBox::warning(this,tr("删除当前人员")
                                    ,tr("你确定删除此人员吗？"),QMessageBox::Yes,QMessageBox::No);
        if(ok==QMessageBox::No) //如果取消
        {
            model->revertAll(); //全部恢复
        }
        else                    //如果确认
        {
            model->submitAll(); //向数据库提交数据
            emit EmitWorkerChanged();   //发送worker数据表内容修改信号
        }
    }
}
/*********《槽函数》刷新数据显示的槽函数****************************/
void ManagerManage::refreshTableViewSlot()
{
    model->setTable("worker"); //指定编辑的数据表为"worker"
    model->select();           //启动查询
    tableView->setModel(model);//将模型显示出来
}
/*********《槽函数》“员工请假”菜单项的槽函数****************************/
void ManagerManage::freeWorkerSlot()
{
    status=2;        //设置执行状态为2
    model->setTable("workerattend");//指定编辑的数据表为"workerattend"
    model->setFilter("workfree='请假' and freestatus='未批准'");//数据筛选
    model->select();//启动查询
    setTableHead(); //显示查询结果
}
/*********《槽函数》“请假审批”菜单项的槽函数****************************/
void ManagerManage::freeConfirmSlot()
{
    if(status==2)   //如果已经查询过请假的员工
    {
        alterCurRow();//提交窗口数据
        model->setTable("workerattend");//指定编辑的数据表为"workerattend"
        model->setFilter("workfree='请假'");//筛选“请假”数据
        setTableHead();//显示查询结果
    }
}
/*********《槽函数》“查看出勤”菜单项的槽函数****************************/
void ManagerManage::attendWorkerSlot()
{
    status=3;           //设置执行状态为2
    model->setTable("workerattend");//指定编辑的数据表为"workerattend"
    model->setFilter("workfree='出勤'");//筛选“出勤”数据
    setTableHead();//显示查询结果
}
/*********提交窗口数据到数据库******************************************/
void ManagerManage::alterCurRow()
{
    model->database().transaction();//启动并判断事务是否支持
    if(model->submitAll())          //将模型中的数据向数据库提交
    {
        model->database().commit(); //正式提交数据
        //qDebug("alter1");
    }
    else                            //如果提交失败
    {
        model->database().rollback();//回滚数据，并输出警告窗口
        QMessageBox::warning(this,tr("tabalModel"),
                             tr("数据库错误:%1").arg(model->lastError().text()));
    }
}
/*********设置输出格式，并显示查询结果********************************/
void ManagerManage::setTableHead()
{
    /**********设置显示的格式******************************/
    //设置显示标头，0位(最左边)，水平排列，字段为“员工账号”
    model->setHeaderData(0,Qt::Horizontal,tr("员工账号"));
    //设置显示标头，1位(左边第二位)，水平排列，字段为“请假/出勤时间”
    model->setHeaderData(1,Qt::Horizontal,tr("请假/出勤"));
    model->setHeaderData(2,Qt::Horizontal,tr("请假/出勤时间"));
    model->setHeaderData(3,Qt::Horizontal,tr("请假理由"));
    model->setHeaderData(4,Qt::Horizontal,tr("是否销假"));
    model->setHeaderData(5,Qt::Horizontal,tr("销假时间"));
    model->setHeaderData(6,Qt::Horizontal,tr("是否批准"));
    model->select();  //启动查询
    tableView->setModel(model);//数据显示
}
/*********系统初始化函数********************************/
void ManagerManage::initSystemSlot()
{
    /**进行系统初始化操作，这里使用自定义的窗口类initSystem，会生成   *
     * 一个初始化窗口，在窗口中选择初始化的5个类别。                 *
     * 详细实现，请参考“initsystem.cpp”文件的相关函数。            *
     * 的实现。*****************************************************/
    initSystem  *pInit = new initSystem;//定义指向初始化类对象的指针
    pInit->show();//窗口显示
}
