#include <optical_flow_navigation.hpp>

int main(int argc, char ** argv){
    ros::init(argc, argv, "uav_controller_node");
	ros::NodeHandle n;
    ros::Rate rate(60);
    const std::string name = "Optical Flow Navigation System";
    OpticalFlowNavigation VisualNavigatoinSystem(n, name);
    while (ros::ok()){
        VisualNavigatoinSystem.OpticalFlowNextImage();
        ros::spinOnce();
        rate.sleep();
    }
    return 0;
}