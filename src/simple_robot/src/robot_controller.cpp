#include <chrono>
#include <memory>

#include "geometry_msgs/msg/twist.hpp"
#include "rclcpp/rclcpp.hpp"


using namespace std::chrono_literals;

/**
 * @brief Simple robot controller for teleoperation
 *
 * This node publishes velocity commands to control the robot in simulation.
 * It demonstrates a simple circular motion pattern.
 *
 * In practice, you would replace this with keyboard teleoperation or
 * autonomous navigation algorithms.
 */
class RobotController : public rclcpp::Node {
public:
  RobotController() : Node("robot_controller") {
    // Create publisher for velocity commands
    cmd_vel_publisher_ =
        this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);

    // Create timer for periodic control commands
    timer_ = this->create_wall_timer(
        100ms, std::bind(&RobotController::control_loop, this));

    RCLCPP_INFO(this->get_logger(), "Robot controller started.");
    RCLCPP_INFO(this->get_logger(), "Publishing velocity commands to /cmd_vel");
  }

private:
  void control_loop() {
    auto twist_msg = geometry_msgs::msg::Twist();

    // Simple control: move forward with slight rotation (circular pattern)
    twist_msg.linear.x = 0.3;  // Forward velocity (m/s)
    twist_msg.angular.z = 0.2; // Rotational velocity (rad/s)

    cmd_vel_publisher_->publish(twist_msg);
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
};

int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RobotController>());
  rclcpp::shutdown();
  return 0;
}
