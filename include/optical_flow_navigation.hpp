#include <ros/ros.h>
#include <iostream>
#include <opencv2/opencv.hpp>
#include "sensor_msgs/Image.h"
#include "mavros_msgs/OpticalFlowRad.h"
#include "image_transport/image_transport.h"
#include <cv_bridge/cv_bridge.h>
#include <sensor_msgs/image_encodings.h>
#include <geometry_msgs/PoseStamped.h>
#include "sensor_msgs/Range.h"
#include "sensor_msgs/Imu.h"
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <random>
#include <opencv2/imgproc.hpp>
//#include "cv_bridge/CvBridge.h"
//#include <cv.h>
//#include <opencv/highgui.h>
using namespace cv;
using namespace std;


class OpticalFlowNavigation{
    public:
    OpticalFlowNavigation(const ros::NodeHandle &n, const std::string &Name);
    void imageCallback(const sensor_msgs::ImageConstPtr& msg);
    void range_downCallback(const sensor_msgs::Range::ConstPtr& msg);
    void gyroscopeCallback(const sensor_msgs::Imu::ConstPtr& msg);
    void                                    OpticalFlowNextImage();
    void                                    send_optical_flow_position(double resp);
    private:
        
        ros::NodeHandle                         n;
        Point2d                                 shift;
        std::string                             name;
        image_transport::ImageTransport         it_;
        Mat                                     image, image_gray, img_scaled_8u,
                                                image_old_gray, prev64f, curr64f;
        double                                  h, field_of_view, pixels_offset_x, pixels_offset_y;
        Range                                   range_msg;
        cv_bridge::CvImagePtr                   ptr_image;
        image_transport::Subscriber             imageSub;
        ros::Subscriber                         range_downSub, gyroscopeSub;
        ros::Publisher                          opticalFlowPub;
        double                                    calculateOpticalFlow();
        void                                    rosNodeInit();
};