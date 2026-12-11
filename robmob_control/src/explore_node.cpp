#include <chrono>
#include <cmath>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/bool.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"
#include "robmob_interfaces/msg/robot_status.hpp"

class ExploreNode : public rclcpp::Node
{
  public:
    ExploreNode(): Node("explore_node"){
      pub_cmd_=this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
      pub_explore_finish_=this->create_publisher<std_msgs::msg::Bool>("explore_finish", 10);
      
      sub_scan_=this->create_subscription<sensor_msgs::msg::LaserScan>(
        "scan", 10, std::bind(&ExploreNode::scan_callback, this, std::placeholders::_1));
      sub_status_=this->create_subscription<robmob_interfaces::msg::RobotStatus>(
        "status", 10, std::bind(&ExploreNode::status_callback, this, std::placeholders::_1));
        
    }

  private:
    void scan_callback()
    {
      auto message=geometry_msgs::msg::Twist();
      message.linear.x = 0.5;
      message.angular.z = 0.1;
      RCLCPP_INFO(this->get_logger(), "Publishing: '%f, %f'", message.linear.x, message.angular.z);
      cmd_->publish(message);
    }
    void status_callback(const robmob_interfaces::msg::RobotStatus::SharedPtr msg)
    {
      RCLCPP_INFO(this->get_logger(), "Received status: '%s'", msg->state.c_str());
    }
    
    rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr pub_explore_finish_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_cmd_;

};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ExploreNode>());
  rclcpp::shutdown();
  return 0;
}
