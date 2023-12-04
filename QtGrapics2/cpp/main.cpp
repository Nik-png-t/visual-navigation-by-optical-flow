#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ros::init(argc, argv, "graphics_node");
	ros::NodeHandle n;
    ros::Rate rate(60);
    const std::string name = "Optical Flow Navigation System Graphics";
    MainWindow w(n, name);
    w.show();

    // int count = 1;
    // auto future1 = std::async(std::launch::async, [&count] {
    //       while (1){
    //         w.updateWindow();
    //         w.show();
    //         std::this_thread::sleep_for(std::chrono::milliseconds(1));
    //     }
    // });
    return a.exec();
}