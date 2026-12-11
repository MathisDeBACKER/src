#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <chrono>
#include <memory>

using namespace std::chrono_literals;

// Publie sur /cmd_vel UNIQUEMENT quand la manette est utilisée.
// - manette absente / débranchée : plus de /joy -> on ne publie rien
// - bouton de sécurité relâché   : un seul Twist nul (arrêt), puis silence
// Ainsi, un autre nœud peut piloter /cmd_vel sans être écrasé.
class TeleopJoy : public rclcpp::Node
{
public:
    TeleopJoy()
    : Node("teleop_joy")
    {
       this->declare_parameter<bool>("require_enable_button", true);
       this->declare_parameter<int>("enable_button", 0);
       this->declare_parameter<int>("axis_linear", 1);    // joystick gauche haut/bas
       this->declare_parameter<int>("axis_angular", 0);   // joystick gauche gauche/droite
       this->declare_parameter<double>("scale_linear", 0.15);
       this->declare_parameter<double>("scale_angular", 0.6);
       this->declare_parameter<double>("joy_timeout", 0.5);  // s sans /joy = manette perdue

       pub_=this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

       sub_=this->create_subscription<sensor_msgs::msg::Joy>(
         "/joy", 10,
         std::bind(&TeleopJoy::joy_callback, this, std::placeholders::_1));

       // Chien de garde : si la manette se débranche pendant qu'on roule,
       // on envoie un arrêt puis on se tait.
       timer_ = this->create_wall_timer(100ms, std::bind(&TeleopJoy::watchdog, this));

       RCLCPP_INFO(this->get_logger(), "my_teleop_node prêt");
     }

private:
    void joy_callback(const sensor_msgs::msg::Joy::SharedPtr msg)
    {
        last_joy_ = this->now();

        bool require_enable = this->get_parameter("require_enable_button").as_bool();
        int enable_btn = this->get_parameter("enable_button").as_int();
        int axis_lin = this->get_parameter("axis_linear").as_int();
        int axis_ang = this->get_parameter("axis_angular").as_int();
        double scale_lin = this->get_parameter("scale_linear").as_double();
        double scale_ang = this->get_parameter("scale_angular").as_double();

        if (require_enable) {
          if (enable_btn < 0 || enable_btn >= static_cast<int>(msg->buttons.size()) ||
              msg->buttons[enable_btn] == 0)
          {
            stop_once();   // bouton relâché : un arrêt, puis plus rien
            return;
          }
        }

        auto twist = geometry_msgs::msg::Twist();
        if (axis_lin >= 0 && axis_lin < static_cast<int>(msg->axes.size())) {
          twist.linear.x = scale_lin * msg->axes[axis_lin];
        }
        if (axis_ang >= 0 && axis_ang < static_cast<int>(msg->axes.size())) {
          twist.angular.z = scale_ang * msg->axes[axis_ang];
        }

        pub_->publish(twist);
        active_ = true;
      }

    void watchdog()
    {
        double timeout = this->get_parameter("joy_timeout").as_double();
        if (active_ && (this->now() - last_joy_).seconds() > timeout) {
          RCLCPP_WARN(this->get_logger(), "Plus de /joy (manette débranchée ?) : arrêt");
          stop_once();
        }
    }

    // Envoie un seul Twist nul si on était en train de piloter.
    void stop_once()
    {
        if (active_) {
          pub_->publish(geometry_msgs::msg::Twist());
          active_ = false;
        }
    }

      bool active_ = false;
      rclcpp::Time last_joy_{0, 0, RCL_ROS_TIME};
      rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
      rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr sub_;
      rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
   {
     rclcpp::init(argc, argv);
     rclcpp::spin(std::make_shared<TeleopJoy>());
     rclcpp::shutdown();
     return 0;
}
