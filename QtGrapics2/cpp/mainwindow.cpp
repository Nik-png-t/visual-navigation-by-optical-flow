
#include "mainwindow.h"




MainWindow::MainWindow(const ros::NodeHandle &n, const std::string &Name, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{   
    this->n = n;
    name = Name;
    ui->setupUi(this);
    
    xGPS = {};
    
    ui->qcustomplotGPS->xAxis->setRange(-100, 100);
    ui->qcustomplotGPS->yAxis->setRange(-100, 100);

    ui->qcustomplotFLOW->xAxis->setRange(-5, 5);
    ui->qcustomplotFLOW->yAxis->setRange(-5, 5);
    thread = new QThread(this);
    connect(this, SIGNAL(destroyed()), thread, SLOT(quit()));
    //connect(&thread, &QThread::started,
    // this, SIGNAL(whileRun()));
    
    thread->start();
    rosNodeInit();
    
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::rosNodeInit(){
    flowSub = n.subscribe("opticalFlowGraphic", 100, &MainWindow::flowCallback, this);
    gpsSub = n.subscribe("mavros/local_position/pose", 100, &MainWindow::gpsCallback, this);
}

void MainWindow::gpsCallback(const geometry_msgs::PoseStamped::ConstPtr& msg){
    poseGPS = *msg;
    xGPS.push_back(poseGPS.pose.position.x);
    yGPS.push_back(poseGPS.pose.position.y);
}

void MainWindow::flowCallback(const geometry_msgs::PoseStamped::ConstPtr& msg){
    poseFLOW = *msg;
    static double x = 0, y = 0;
    x += poseFLOW.pose.position.x;y += poseFLOW.pose.position.y;
    xFLOW.push_back(poseFLOW.pose.position.x);
    yFLOW.push_back(poseFLOW.pose.position.y);
}
void MainWindow::whileRun(){
    while (1){
        updateWindow();
    }
}

void MainWindow::updateWindow(){

    
    ui->qcustomplotFLOW->addGraph();
    ui->qcustomplotGPS->addGraph();
    ui->qcustomplotGPS->graph(0)->addData(xGPS, yGPS);
    ui->qcustomplotFLOW->graph(0)->addData(xFLOW, yFLOW);

    ui->qcustomplotGPS->replot();
    ui->qcustomplotFLOW->replot();
}
void MainWindow::on_pushButton_clicked(){
    //ui->qcustomplotFLOW->clearGraphs();
    //ui->qcustomplotGPS->clearGraphs();
    while (1){
    updateWindow();
    ros::spinOnce();
    show();}
}