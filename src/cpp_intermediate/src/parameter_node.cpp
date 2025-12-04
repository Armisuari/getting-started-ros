#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

/**
 * @brief Node demonstrating ROS2 parameter usage
 *
 * Parameters allow dynamic configuration of nodes at runtime
 */
class ParameterNode : public rclcpp::Node {
public:
  ParameterNode() : Node("parameter_node") {
    // Declare parameters with default values
    this->declare_parameter<std::string>("my_string", "Hello ROS2");
    this->declare_parameter<int>("my_int", 42);
    this->declare_parameter<double>("my_double", 3.14);

    // Create a timer to periodically read and display parameters
    timer_ = this->create_wall_timer(
        2s, std::bind(&ParameterNode::timer_callback, this));

    RCLCPP_INFO(this->get_logger(), "Parameter node started.");
    RCLCPP_INFO(this->get_logger(), "Try changing parameters with:");
    RCLCPP_INFO(this->get_logger(),
                "  ros2 param set /parameter_node my_string 'New Value'");
  }

private:
  void timer_callback() {
    // Get current parameter values
    std::string my_string = this->get_parameter("my_string").as_string();
    int my_int = this->get_parameter("my_int").as_int();
    double my_double = this->get_parameter("my_double").as_double();

    RCLCPP_INFO(this->get_logger(), "Current parameters:");
    RCLCPP_INFO(this->get_logger(), "  my_string: %s", my_string.c_str());
    RCLCPP_INFO(this->get_logger(), "  my_int: %d", my_int);
    RCLCPP_INFO(this->get_logger(), "  my_double: %.2f", my_double);
  }

  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ParameterNode>());
  rclcpp::shutdown();
  return 0;
}
