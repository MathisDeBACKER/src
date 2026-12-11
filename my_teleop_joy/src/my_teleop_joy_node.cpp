#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <memory>

class TeleopJoy : public rclcpp::Node
{
public:
    TeleopJoy()
    : Node("teleop_joy"), count_(0)
    {
       this->declare_parameter<bool>("require_enable_button", true);
       this->declare_parameter<int>("enable_button", 0);
       this->declare_parameter<int>("axis_linear", 0);
       this->declare_parameter<int>("axis_angular", 1);
       this->declare_parameter<double>("scale_linear", 0.15);
       this->declare_parameter<double>("scale_angular", 0.6);

       pub_=this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

       sub_=this->create_subscription<sensor_msgs::msg::Joy>(
         "/joy", 10,
         std::bind(&TeleopJoy::joy_callback, this, std::placeholders::_1));

       RCLCPP_INFO(this->get_logger(), "my_teleop_node prêt");
     }

private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
    {
        bool require_enable = this->get_parameter("require_enable_button").as_bool();
        int enable_btn = this->get_parameter("enable_button").as_int();
        int axis_lin = this->get_parameter("axis_linear").as_int();
        int axis_ang = this->get_parameter("axis_angular").as_int();
        double scale_lin = this->get_parameter("scale_linear").as_double();
        double scale_ang = this->get_parameter("scale_angular").as_double();

        auto twist = geometry_msgs::msg::Twist();

        if (require_enable) {
          if (enable_btn < 0 || enable_btn >= static_cast<int>(msg->buttons.size()) ||
              msg->buttons[enable_btn] == 0)
          {
            pub_->publish(twist);
            return;
          }
        }

        if (axis_lin < static_cast<int>(msg->axes.size())) {
          twist.linear.x = scale_lin * msg->axes[axis_lin];
        }
        if (axis_ang < static_cast<int>(msg->axes.size())) {
          twist.angular.z = scale_ang * msg->axes[axis_ang];
        }

        pub_->publish(twist);
      }

      rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
      rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr sub_;
};

int main(int argc, char * argv[])
   {
     rclcpp::init(argc, argv);
     rclcpp::spin(std::make_shared<TeleopJoy>());
     rclcpp::shutdown();
     return 0;
}
