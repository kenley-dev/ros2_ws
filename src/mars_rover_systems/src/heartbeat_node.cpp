#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "mars_rover_systems/heartbeat.hpp"
#include "rclcpp/rclcpp.hpp"

// Thin ROS wrapper: handles the timer, clock and logging.
// The message itself is built by the Heartbeat core class.
class HeartbeatNode : public rclcpp::Node
{
public:
  explicit HeartbeatNode(const std::string & rover_name, double timer_period = 0.2)
  : Node(rover_name), heartbeat_(this->get_name())
  {
    // create a timer sending two parameters:
    // - the duration between two callbacks (timer_period seconds)
    // - the timer function (timer_callback)
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(static_cast<int>(timer_period * 1000)),
      std::bind(&HeartbeatNode::timer_callback, this));
  }

private:
  void timer_callback()
  {
    const std::string message = heartbeat_.make_message(this->get_clock()->now().nanoseconds());
    RCLCPP_INFO(this->get_logger(), "%s", message.c_str());
  }

  mars_rover_systems::Heartbeat heartbeat_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  // initialize the ROS2 communication
  rclcpp::init(argc, argv);
  // create the node
  auto node = std::make_shared<HeartbeatNode>("mars_rover_1", 1.0);
  // keeps the node alive, waits for a request to kill the node (ctrl+c)
  rclcpp::spin(node);
  // shutdown the ROS2 communication
  rclcpp::shutdown();
  return 0;
}
