#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

/**
 * @brief A simple ROS2 subscriber node that receives string messages
 *
 * This class demonstrates the basic structure of a ROS2 subscriber node in C++.
 * It subscribes to the "chatter" topic and prints received messages.
 */
class ListenerNode : public rclcpp::Node {
public:
  ListenerNode() : Node("listener") {
    // Create a subscription on the "chatter" topic with queue size 10
    // The std::bind creates a callback function that calls topic_callback
    subscription_ = this->create_subscription<std_msgs::msg::String>(
        "chatter", 10,
        std::bind(&ListenerNode::topic_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "Listener node has been started.");
  }

private:
  /**
   * @brief Callback function executed when a message is received
   *
   * @param msg The received message
   */
  void topic_callback(const std_msgs::msg::String::SharedPtr msg) const {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
  }

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char *argv[]) {
  // Initialize ROS2
  rclcpp::init(argc, argv);

  // Create and spin the node
  rclcpp::spin(std::make_shared<ListenerNode>());

  // Cleanup
  rclcpp::shutdown();
  return 0;
}
