#include <chrono>
#include <memory>

#include "example_interfaces/srv/add_two_ints.hpp"
#include "rclcpp/rclcpp.hpp"


using namespace std::chrono_literals;

/**
 * @brief Service Client that requests addition of two integers
 */
class AddTwoIntsClient : public rclcpp::Node {
public:
  AddTwoIntsClient() : Node("add_two_ints_client") {
    // Create a client for the service
    client_ = this->create_client<example_interfaces::srv::AddTwoInts>(
        "add_two_ints");
  }

  /**
   * @brief Send a request to add two numbers
   *
   * @param a First integer
   * @param b Second integer
   */
  void send_request(int64_t a, int64_t b) {
    // Wait for the service to be available
    while (!client_->wait_for_service(1s)) {
      if (!rclcpp::ok()) {
        RCLCPP_ERROR(this->get_logger(),
                     "Interrupted while waiting for service.");
        return;
      }
      RCLCPP_INFO(this->get_logger(), "Waiting for service to appear...");
    }

    // Create the request
    auto request =
        std::make_shared<example_interfaces::srv::AddTwoInts::Request>();
    request->a = a;
    request->b = b;

    // Send the request asynchronously
    RCLCPP_INFO(this->get_logger(), "Sending request: %ld + %ld", a, b);

    auto result_future = client_->async_send_request(request);

    // Wait for the result
    if (rclcpp::spin_until_future_complete(this->get_node_base_interface(),
                                           result_future) ==
        rclcpp::FutureReturnCode::SUCCESS) {
      auto result = result_future.get();
      RCLCPP_INFO(this->get_logger(), "Result: %ld + %ld = %ld", a, b,
                  result->sum);
    } else {
      RCLCPP_ERROR(this->get_logger(), "Failed to call service");
    }
  }

private:
  rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedPtr client_;
};

int main(int argc, char *argv[]) {
  rclcpp::init(argc, argv);

  // Check command line arguments
  if (argc != 3) {
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),
                 "Usage: add_two_ints_client <a> <b>");
    return 1;
  }

  auto client_node = std::make_shared<AddTwoIntsClient>();
  client_node->send_request(atoll(argv[1]), atoll(argv[2]));

  rclcpp::shutdown();
  return 0;
}
