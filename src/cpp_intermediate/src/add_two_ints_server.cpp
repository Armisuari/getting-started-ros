#include <memory>

#include "example_interfaces/srv/add_two_ints.hpp"
#include "rclcpp/rclcpp.hpp"


/**
 * @brief Service Server that adds two integers
 *
 * This demonstrates the service pattern in ROS2, which is a request/response
 * communication method (unlike pub/sub which is one-way).
 */
class AddTwoIntsServer : public rclcpp::Node {
public:
  AddTwoIntsServer() : Node("add_two_ints_server") {
    // Create a service with the callback function
    service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
        "add_two_ints",
        std::bind(&AddTwoIntsServer::add_callback, this, std::placeholders::_1,
                  std::placeholders::_2));

    RCLCPP_INFO(this->get_logger(), "Service server is ready to add two ints.");
  }

private:
  /**
   * @brief Callback function for the service
   *
   * @param request The incoming request with two integers
   * @param response The response object to fill with the sum
   */
  void add_callback(
      const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request>
          request,
      std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response) {
    response->sum = request->a + request->b;
    RCLCPP_INFO(this->get_logger(), "Incoming request: a=%ld, b=%ld",
                request->a, request->b);
    RCLCPP_INFO(this->get_logger(), "Sending response: sum=%ld", response->sum);
  }

  rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr service_;
};

int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AddTwoIntsServer>());
  rclcpp::shutdown();
  return 0;
}
