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
    void get_image();
    void create_window();
    void imageCallback(const sensor_msgs::ImageConstPtr& msg);
    void range_downCallback(const sensor_msgs::Range::ConstPtr& msg);
    void gyroscopeCallback(const sensor_msgs::Imu::ConstPtr& msg);
    void                                    OpticalFlowNextImage();
    void                                    send_optical_flow_position();
    bool                                    check_point_near(vector<Point2f> p0, Point2f p_add, int num_pass = -1);
    private:
        ros::NodeHandle                         n;
        std::string                             name;
        vector<Scalar>                          colors;
        RNG                                     rng;
        image_transport::ImageTransport         it_;
        Mat                                     image, image_gray, img_scaled_8u;
        Mat                                     image_old_gray;
        Mat                                     mask, hann, prev64f, curr64f;
        vector<Point2f>                         good_new_p, p0, p1, p_add;
        double                                  h, width, field_of_view, gyroscope_measurement_x, 
                                                gyroscope_measurement_y,gyroscope_measurement_w, x, y, t,
                                                gyroscope_measurement_z, conversion_from_p_to_r,
                                                conversion_from_p_to_r_width, conversion_from_p_to_r_height,
                                                pixels_offset_x, pixels_offset_y, time_stamp_h;
        Range                                   range_msg;
        vector<uchar>                           status;
        vector<float>                           err;
        vector<double>                          coordinate_offset, flow, offset_coordinates; 
        cv_bridge::CvImagePtr                   ptr_image;
        image_transport::Subscriber             imageSub;
        ros::Subscriber                         range_downSub, gyroscopeSub;
        ros::Publisher                          opticalFlowPub, opticalFlowPubGraphic;
        int                                     amount_of_points;
        void                                    calculate_conversion_pix_to_rad();
        void                                    calculateOpticalFlow(Mat image_gray);
        void                                    calculateOffsetCoordinate();
        
        void                                    rosNodeInit();
};