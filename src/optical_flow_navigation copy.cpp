#include <optical_flow_navigation.hpp>



OpticalFlowNavigation::OpticalFlowNavigation(const ros::NodeHandle &n, const std::string &Name) : it_(n){
    this->n = n;
    name = Name;

    t = 6*1e-1;
    width = 800;
    field_of_view = 1.3962634;
    amount_of_points = 20;
    time_stamp_h = 0.0001;
    h = 0;
    x = 0;
    y = 0;
    gyroscope_measurement_x = 0;
    gyroscope_measurement_y = 0;
    gyroscope_measurement_w = 0;
    conversion_from_p_to_r = 0;
    srand((unsigned) time(NULL));

    flow = {0.0, 0.0};
    offset_coordinates = {0.0, 0.0};
    pixels_offset_x = 0;
    pixels_offset_y = 0;
    rosNodeInit();
    calculate_conversion_pix_to_rad();
    
    //cv::namedWindow("Test");

}



void OpticalFlowNavigation::rosNodeInit(){
    imageSub = it_.subscribe("/iris/usb_cam/image_raw", 100, &OpticalFlowNavigation::imageCallback, this);
    range_downSub = n.subscribe("/range_down", 100, &OpticalFlowNavigation::range_downCallback, this);
    gyroscopeSub = n.subscribe("/mavros/imu/data_raw", 100, &OpticalFlowNavigation::gyroscopeCallback, this);
    opticalFlowPub = n.advertise<mavros_msgs::OpticalFlowRad>("/mavros/px4flow/raw/send", 100);
    opticalFlowPubGraphic = n.advertise<geometry_msgs::PoseStamped>("opticalFlowGraphic", 100);
}
void OpticalFlowNavigation::gyroscopeCallback(const sensor_msgs::Imu::ConstPtr& msg){
  gyroscope_measurement_x = msg->angular_velocity.x;
  gyroscope_measurement_y = msg->angular_velocity.y;
  gyroscope_measurement_z = msg->angular_velocity.z;
  gyroscope_measurement_w = msg->orientation.w;
}
void  OpticalFlowNavigation::range_downCallback(const sensor_msgs::Range::ConstPtr& msg){
    static double time_stamp = ros::Time::now().toNSec();
    time_stamp_h = (ros::Time::now().toNSec() - time_stamp) ? (ros::Time::now().toNSec() - time_stamp) : 0;
    h = msg->range;
    time_stamp = ros::Time::now().toNSec();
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
    image =  ptr_image->image;
    double min = 800;
    double max = 1000;
    cv::Mat(ptr_image->image-min).convertTo(img_scaled_8u, CV_8UC1, 255. / (max - min));
    cv::cvtColor(img_scaled_8u, image_gray, COLOR_BGR2GRAY);
    //int keyboard = waitKey(25);
    //if (keyboard == 'q' || keyboard == 27){};
}

void OpticalFlowNavigation::OpticalFlowNextImage(){
  // calculate optical flow
    static double x = 0, y = 0;
    calculateOpticalFlow(image_gray);
    // calculate offset coordinates
    send_optical_flow_position();
    //calculateOffsetCoordinate();


    //x += offset_coordinates[0]*cos(gyroscope_measurement_z)+offset_coordinates[1]*sin(gyroscope_measurement_z);
    //y += offset_coordinates[1]*cos(gyroscope_measurement_z)+offset_coordinates[0]*sin(gyroscope_measurement_z);

    //cout <<"Coordinate: "<< x * 0.1  << " " << y * 0.1 << endl;
    // Update GUI Window
    
    
}

void OpticalFlowNavigation::calculate_conversion_pix_to_rad(){
  double fov_rad = field_of_view * M_PI / 180.0;
  conversion_from_p_to_r_width = field_of_view / 320;
  conversion_from_p_to_r_height = field_of_view / 240;
}

void OpticalFlowNavigation::calculateOpticalFlow(Mat image_gray){
  
  if (!image_old_gray.empty()){
    
      //y = 0, x = 0;
      
      //center = round([w h]/2);

      
      image_old_gray.convertTo(prev64f, CV_64F);
      image_gray.convertTo(curr64f, CV_64F);
      Point2d shift = phaseCorrelate(prev64f, curr64f, hann);
      if (true){
      pixels_offset_x = shift.x;
      pixels_offset_y = shift.y;}
      else{pixels_offset_x = 0;
          pixels_offset_y = 0;}

      //TermCriteria criteria = TermCriteria((TermCriteria::COUNT) + (TermCriteria::EPS), 30, 0.01);
      //calcOpticalFlowPyrLK(image_old_gray, image_gray, p0, p1, status, err, Size(21, 21), 3, criteria);
      // tracking the good points
      // for(uint i = 0; i < flow.cols; i++)
      // {
      //   for(uint j = 0; j < flow.rows; j++){
      //     // Select good points
      //      //and check_point_near(p1, p1[i], i)
      //         //good_new_p.push_back(p1[i]);
      //         x += flow.col(i).row(j).at<double>(0);
      //         y += flow.col(i).row(j).at<double>(1);
      //         // draw the tracks
      //         //line(mask,p1[i], p0[i], Scalar(256,256,256), 1);
      //         //circle(image_gray, p1[i], 3, Scalar(256,256,256), -1);
      //         //cout << flow.at<double>(i,j,0) << endl;
              
      //         }
          
      // } 
      //cout << size << endl;
      
      // Now update the previous frame and previous points
      //pixels_offset_x = (size) ? x/size : 0;
      //pixels_offset_y = (size) ? y/size : 0;
      //cout << x/good_new_p.size() << " " << y/good_new_p.size() << " " << good_new_p.size() << " " << p0[0].x << endl;
      image_old_gray = image_gray.clone();
      //p0 = good_new_p;
      //good_new_p.clear();
      // cout << flow.size() << endl;
      // if (p0.size() < amount_of_points){
      //   p_add.clear();
      //   goodFeaturesToTrack(image_old_gray, p_add, 50, 0.2, 5, Mat(), 3, false, 0.04);
      //   for (int i = 0; i < p_add.size(); i++){
      //     if (p0.size() == amount_of_points)break;
      //     if (check_point_near(p0, p_add[i]))p0.push_back(p_add[i]);//cout << "+1 boost" << endl;
      //   }
      // }

      //Mat img;
      //add(image_old_gray, Mat(),img);
      //cv::imshow("Test", img);

      //int keyboard = waitKey(25);
      //if (keyboard == 'q' || keyboard == 27){};
    }
    
    else{
      
      image_old_gray = image_gray.clone();
      createHanningWindow(hann, Size(320, 240), CV_64F);
      //mask = Mat::zeros(image_old_gray.size(), image_old_gray.type());
      //goodFeaturesToTrack(image_old_gray, p0, amount_of_points, 0.3, 80, Mat(), 7, false, 0.04);
    }
  
}

// bool OpticalFlowNavigation::check_point_near(vector<Point2f> p0, Point2f p_add, int num_pass){
//   bool check = true;
//   static const int distance = 15;
//   for (int i = 0; i < p0.size(); i++){
//     if (i == num_pass) continue;
//     if ((int)p0[i].x-distance < (int)p_add.x and (int)p_add.x < (int)p0[i].x+distance and 
//         (int)p0[i].y-distance < (int)p_add.y and (int)p_add.y < (int)p0[i].y+distance){check = false;break;}
//   }
//   return check;
// }

// void OpticalFlowNavigation::calculateOffsetCoordinate(){
//  static double t = ros::Time::now().toSec();
//   static double delta_t = 0;
//   delta_t = (ros::Time::now().toSec() - t) ? (ros::Time::now().toSec() - t) : 0.01;
//   if (pixels_offset_x && pixels_offset_y){
    
//     offset_coordinates[0] = (h * (field_of_view) * pixels_offset_x) / (delta_t * 320) - h * gyroscope_measurement_x;
//     offset_coordinates[1] = (h * (field_of_view) * pixels_offset_y) / (delta_t * 240) - h * gyroscope_measurement_y;
//   }
//   t = ros::Time::now().toSec();
//   geometry_msgs::PoseStamped msg;
//   msg.pose.position.x = -offset_coordinates[0];
//   msg.pose.position.y = -offset_coordinates[1];
//   opticalFlowPubGraphic.publish(msg);
//   //cout << offset_coordinates[0] << " " << offset_coordinates[1] << endl;
// }

void OpticalFlowNavigation::send_optical_flow_position(){
  mavros_msgs::OpticalFlowRad msg;

  static double time_stamp = 0;
  static double TimeDeltaDistance = ros::Time::now().toNSec(); 
  
  time_stamp = (ros::Time::now().toNSec() - TimeDeltaDistance)*1e-3;
  //time_stamp = time_stamp > 0 ? time_stamp : 4000;

  msg.header.stamp.sec = ros::Time::now().toSec();
  msg.header.stamp.nsec = ros::Time::now().toNSec();
  msg.integration_time_us = time_stamp;
  msg.time_delta_distance_us = time_stamp_h*1e-3;
  msg.integrated_x = pixels_offset_x*conversion_from_p_to_r_width; 
  msg.integrated_y = pixels_offset_y*conversion_from_p_to_r_height; 
  cout << gyroscope_measurement_x << " " << gyroscope_measurement_y << endl;
  msg.integrated_xgyro = gyroscope_measurement_x;
  msg.integrated_ygyro = gyroscope_measurement_y;
  msg.integrated_zgyro = gyroscope_measurement_z;
  msg.temperature = 0.0827;
  msg.distance = h;
  msg.quality = 250;
  
  opticalFlowPub.publish(msg);

  TimeDeltaDistance = ros::Time::now().toNSec();
}
