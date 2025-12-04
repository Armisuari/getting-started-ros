#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

/**
 * @brief A simple ROS2 publisher node that sends string messages
 * 
 * This class demonstrates the basic structure of a ROS2 publisher node in C++.
 * It publishes a "Hello World" message with an incrementing counter every 500ms.
 */
class TalkerNode : public rclcpp::Node
{
public:
  TalkerNode()
  : Node("talker"), count_(0)
  {
    // Create a publisher on the "chatter" topic with queue size 10
    publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
    
    // Create a timer that calls timer_callback every 500ms
    timer_ = this->create_wall_timer(
      500ms, std::bind(&TalkerNode::timer_callback, this));
    
    RCLCPP_INFO(this->get_logger(), "Talker node has been started.");
  }

private:
  /**
   * @brief Callback function executed by the timer
   * 
   * This function is called every 500ms and publishes a message
   */
  void timer_callback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello World! Count: " + std::to_string(count_++);
    
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  // Initialize ROS2
  rclcpp::init(argc, argv);
  
  // Create and spin the node (spin keeps the node alive and processes callbacks)
  rclcpp::spin(std::make_shared<TalkerNode>());
  
  // Cleanup
  rclcpp::shutdown();
  return 0;
}
