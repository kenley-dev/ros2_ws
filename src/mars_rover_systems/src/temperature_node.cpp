#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include <std_msgs/msg/float64.hpp>
#include "mars_rover_systems/temperature.hpp"
#include "rclcpp/rclcpp.hpp"

// Thin ROS wrapper: handles the timer and logging.
// The readings and the "is it hot?" decision come from the Temperature core class.
class TemperatureNode : public rclcpp::Node
{
public:
  TemperatureNode(const std::string & rover_name, double timer_period)
  : Node(rover_name)
  {
    publisher_ = this->create_publisher<std_msgs::msg::Float64>("temperature", 10);
    
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(static_cast<int>(timer_period * 1000)),
      std::bind(&TemperatureNode::timer_callback, this));
  }

private:
  void timer_callback()
  {
    const double reading = temperature_.read();
    const std::string message = temperature_.make_message(reading);
    
    std_msgs::msg::Float64 msg;
    msg.data = reading;
    publisher_->publish(msg);
    
    if (temperature_.is_hot(reading)) {
      RCLCPP_WARN(this->get_logger(), "%s", message.c_str());
    } else {
      RCLCPP_INFO(this->get_logger(), "%s", message.c_str());
    }
  }

  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
  mars_rover_systems::Temperature temperature_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<TemperatureNode>("mars_rover_1", 1.0);
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
