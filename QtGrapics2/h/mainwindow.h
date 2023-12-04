
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <ros/ros.h>
#include "../cpp/ui_mainwindow.h"
#include <geometry_msgs/PoseStamped.h>
#include <QtCore/QThread>
#include <thread>
#include <future>



QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(const ros::NodeHandle &n, const std::string &Name, QWidget *parent = nullptr);
    ~MainWindow();
    void updateWindow();
    void rosNodeInit();
public slots:
    void on_pushButton_clicked();
    void whileRun();
signals:
    void pushButton();
private:
    ros::Subscriber flowSub, gpsSub;
    geometry_msgs::PoseStamped poseGPS, poseFLOW;
    QThread* thread;

    void flowCallback(const geometry_msgs::PoseStamped::ConstPtr& msg);
    void gpsCallback(const geometry_msgs::PoseStamped::ConstPtr& msg);
    Ui::MainWindow *ui;
    double h, X;
    int N;
    ros::NodeHandle  n;
    std::string name;

    QVector<double> xGPS, yGPS, xFLOW, yFLOW;
};


 


#endif // MAINWINDOW_H
