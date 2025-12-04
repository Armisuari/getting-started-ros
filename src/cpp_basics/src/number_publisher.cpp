#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

using namespace std::chrono_literals;

/**
 * @brief A number publisher node for practice
 *
 * This node publishes incrementing integer values on the "number" topic.
 * It's a simple example to practice with different message types.
 */
class NumberPublisher : public rclcpp::Node {
public:
  NumberPublisher() : Node("number_publisher"), number_(0) {
    publisher_ = this->create_publisher<std_msgs::msg::Int32>("number", 10);
    timer_ = this->create_wall_timer(
        1s, std::bind(&NumberPublisher::publish_number, this));

    RCLCPP_INFO(this->get_logger(), "Number publisher has been started.");
  }

private:
  void publish_number() {
    auto msg = std_msgs::msg::Int32();
    msg.data = number_++;

    RCLCPP_INFO(this->get_logger(), "Publishing number: %d", msg.data);
    publisher_->publish(msg);
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
  int number_;
};

int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<NumberPublisher>());
  rclcpp::shutdown();
  return 0;
}
