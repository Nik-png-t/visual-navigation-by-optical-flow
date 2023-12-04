#include <optical_flow_navigation.hpp>



OpticalFlowNavigation::OpticalFlowNavigation(const ros::NodeHandle &n, const std::string &Name) : it_(n){
    this->n = n;
    name = Name;
    field_of_view = 1.3962634;
    h = 0;
    srand((unsigned) time(NULL));
    pixels_offset_x = 0;
    pixels_offset_y = 0;
    rosNodeInit();
    namedWindow("current Image");
}

void OpticalFlowNavigation::rosNodeInit(){
    imageSub = it_.subscribe("/iris/camera1/image_raw", 1, &OpticalFlowNavigation::imageCallback, this);
    range_downSub = n.subscribe("/range_down", 1, &OpticalFlowNavigation::range_downCallback, this);
    opticalFlowPub = n.advertise<mavros_msgs::OpticalFlowRad>("/mavros/px4flow/raw/send", 1);
}

void  OpticalFlowNavigation::range_downCallback(const sensor_msgs::Range::ConstPtr& msg){
    //static double time_stamp_ = ros::Time::now().toSec();
    //time_stamp_h = (ros::Time::now().toSec() - time_stamp_);
    h = msg->range;
    //time_stamp_ = ros::Time::now().toSec();
}
void  OpticalFlowNavigation::imageCallback(const sensor_msgs::ImageConstPtr& msg)
{
    try
    {
      ptr_image = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::BGR8);
    }
    catch (cv_bridge::Exception& e)
    {
      ROS_ERROR("cv_bridge exception: %s", e.what());
      return;
    }
    //img_scaled_8u =  ptr_image->image;
    double min = 800;
    double max = 1000;
    cv::Mat(ptr_image->image-min).convertTo(img_scaled_8u, CV_8UC1, 255. / (max - min));
    cv::cvtColor(img_scaled_8u, image_gray, COLOR_BGR2GRAY); //question
    imshow("current Image", image_gray);
    send_optical_flow_position(calculateOpticalFlow()); 

    
}
void OpticalFlowNavigation::OpticalFlowNextImage(){
    
    
}



double OpticalFlowNavigation::calculateOpticalFlow(){
  
  if (!image_old_gray.empty()){
      image_old_gray.convertTo(prev64f, CV_32F);
      image_gray.convertTo(curr64f, CV_32F); // question
      double resp = 0;
      shift = phaseCorrelate(prev64f, curr64f, noArray(), &resp);
      pixels_offset_x = shift.x;
      pixels_offset_y = shift.y;

      cout << pixels_offset_x<< " " << pixels_offset_y <<  " " << int(resp*100) <<  endl;
      image_old_gray = image_gray.clone();
      return resp;
    }
    
    else{
      image_old_gray = image_gray.clone();
      
      //createHanningWindow(hann, Size(800, 800), CV_32F);
      return 0.1;
    }
  
}


void OpticalFlowNavigation::send_optical_flow_position(double resp){
  mavros_msgs::OpticalFlowRad msg;
  static double time_stamp = 0;
  static double TimeDeltaDistance = ros::Time::now().toSec(); 
  
  time_stamp = (ros::Time::now().toSec() - TimeDeltaDistance);
  msg.header.stamp = ros::Time::now();
  msg.integration_time_us = time_stamp*1e6;
  msg.integrated_x = -1*((pixels_offset_y/image_gray.size().height)*field_of_view);
  msg.integrated_y = -1*((pixels_offset_x/image_gray.size().width)*field_of_view);
  msg.distance = h;
  msg.quality = int((resp < 1.0?resp: 1) * 255);
  
  opticalFlowPub.publish(msg);

  TimeDeltaDistance = ros::Time::now().toSec();
}
