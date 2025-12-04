# ROS2 C++ Development Guide

Best practices and patterns for developing ROS2 applications in C++.

## ROS2 C++ API Overview

ROS2 C++ uses **rclcpp** (ROS Client Library for C++), which provides the core APIs for nodes, publishers, subscribers, services, and more.

## Node Structure

### Basic Node Template

```cpp
#include "rclcpp/rclcpp.hpp"

class MyNode : public rclcpp::Node
{
public:
  MyNode() : Node("my_node_name")
  {
    // Initialize node components here
    RCLCPP_INFO(this->get_logger(), "Node initialized");
  }

private:
  // Member variables (publishers, subscribers, etc.)
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MyNode>());
  rclcpp::shutdown();
  return 0;
}
```

## Publishers

### Creating a Publisher

```cpp
#include "std_msgs/msg/string.hpp"

class PublisherNode : public rclcpp::Node
{
public:
  PublisherNode() : Node("publisher_node")
  {
    // create_publisher<MessageType>(topic_name, queue_size)
    publisher_ = this->create_publisher<std_msgs::msg::String>("topic", 10);
    
    // Timer to publish periodically
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(500),
      std::bind(&PublisherNode::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello!";
    publisher_->publish(message);
  }

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};
```

**Key Points:**
- Use `SharedPtr` for all ROS2 objects (publishers, subscribers, etc.)
- Queue size determines how many messages to buffer
- Timers are useful for periodic publishing

## Subscribers

### Creating a Subscriber

```cpp
class SubscriberNode : public rclcpp::Node
{
public:
  SubscriberNode() : Node("subscriber_node")
  {
    // create_subscription<MessageType>(topic, qos, callback)
    subscription_ = this->create_subscription<std_msgs::msg::String>(
      "topic", 10,
      std::bind(&SubscriberNode::topic_callback, this, std::placeholders::_1));
  }

private:
  void topic_callback(const std_msgs::msg::String::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(), "Received: '%s'", msg->data.c_str());
  }

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};
```

**Key Points:**
- Callback function is called when a message arrives
- Use `const MessageType::SharedPtr` for callback parameter
- Callbacks should be fast (don't block)

## Services

### Service Server

```cpp
#include "example_interfaces/srv/add_two_ints.hpp"

class ServiceServer : public rclcpp::Node
{
public:
  ServiceServer() : Node("service_server")
  {
    service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
      "add_two_ints",
      std::bind(&ServiceServer::handle_request, this,
                std::placeholders::_1, std::placeholders::_2));
  }

private:
  void handle_request(
    const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request> request,
    std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response)
  {
    response->sum = request->a + request->b;
    RCLCPP_INFO(this->get_logger(), "%ld + %ld = %ld",
                request->a, request->b, response->sum);
  }

  rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr service_;
};
```

### Service Client

```cpp
class ServiceClient : public rclcpp::Node
{
public:
  ServiceClient() : Node("service_client")
  {
    client_ = this->create_client<example_interfaces::srv::AddTwoInts>("add_two_ints");
  }

  void send_request(int64_t a, int64_t b)
  {
    // Wait for service
    while (!client_->wait_for_service(std::chrono::seconds(1))) {
      RCLCPP_INFO(this->get_logger(), "Waiting for service...");
    }

    auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();
    request->a = a;
    request->b = b;

    // Async call
    auto future = client_->async_send_request(request);
    
    // Wait for result
    if (rclcpp::spin_until_future_complete(this->get_node_base_interface(), future) ==
        rclcpp::FutureReturnCode::SUCCESS)
    {
      RCLCPP_INFO(this->get_logger(), "Result: %ld", future.get()->sum);
    }
  }

private:
  rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedPtr client_;
};
```

## Parameters

### Declaring and Using Parameters

```cpp
class ParameterNode : public rclcpp::Node
{
public:
  ParameterNode() : Node("parameter_node")
  {
    // Declare parameters with default values
    this->declare_parameter<std::string>("robot_name", "my_robot");
    this->declare_parameter<int>("max_speed", 10);
    this->declare_parameter<double>("update_rate", 50.0);
    
    // Read parameters
    std::string name = this->get_parameter("robot_name").as_string();
    int speed = this->get_parameter("max_speed").as_int();
    
    RCLCPP_INFO(this->get_logger(), "Robot: %s, Speed: %d", name.c_str(), speed);
    
    // Add parameter change callback
    param_callback_handle_ = this->add_on_set_parameters_callback(
      std::bind(&ParameterNode::parameters_callback, this, std::placeholders::_1));
  }

private:
  rcl_interfaces::msg::SetParametersResult parameters_callback(
    const std::vector<rclcpp::Parameter> & parameters)
  {
    auto result = rcl_interfaces::msg::SetParametersResult();
    result.successful = true;
    
    for (const auto & param : parameters) {
      RCLCPP_INFO(this->get_logger(), "Parameter changed: %s", param.get_name().c_str());
    }
    
    return result;
  }

  OnSetParametersCallbackHandle::SharedPtr param_callback_handle_;
};
```

## Logging

ROS2 provides several logging levels:

```cpp
RCLCPP_DEBUG(this->get_logger(), "Debug message");
RCLCPP_INFO(this->get_logger(), "Info message");
RCLCPP_WARN(this->get_logger(), "Warning message");
RCLCPP_ERROR(this->get_logger(), "Error message");
RCLCPP_FATAL(this->get_logger(), "Fatal message");

// Throttled logging (max once per second)
RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 1000, "Throttled message");

// Once-only logging
RCLCPP_INFO_ONCE(this->get_logger(), "This prints only once");
```

## Memory Management

### Smart Pointers

ROS2 C++ heavily uses smart pointers:

```cpp
// SharedPtr - reference counted, automatically deleted
std::shared_ptr<MyNode> node = std::make_shared<MyNode>();

// UniquePtr - single ownership
std::unique_ptr<MyClass> obj = std::make_unique<MyClass>();
```

**Rules:**
- Use `std::make_shared` and `std::make_unique`
- Never use raw `new`/`delete`
- Messages are passed as `SharedPtr` in callbacks

### Message Memory

```cpp
// Creating messages
auto msg = std_msgs::msg::String();  // Stack allocated
msg.data = "Hello";

// Or shared pointer (preferred for complex messages)
auto msg = std::make_shared<std_msgs::msg::String>();
msg->data = "Hello";
```

## Timers

```cpp
using namespace std::chrono_literals;

class TimerNode : public rclcpp::Node
{
public:
  TimerNode() : Node("timer_node")
  {
    // Timer with lambda
    timer1_ = this->create_wall_timer(
      500ms,
      [this]() { RCLCPP_INFO(this->get_logger(), "Timer 1"); });
    
    // Timer with member function
    timer2_ = this->create_wall_timer(
      1s,
      std::bind(&TimerNode::timer_callback, this));
  }

private:
  void timer_callback() {
    RCLCPP_INFO(this->get_logger(), "Timer 2");
  }

  rclcpp::TimerBase::SharedPtr timer1_;
  rclcpp::TimerBase::SharedPtr timer2_;
};
```

## Best Practices

### 1. **Single Responsibility**
Each node should do one thing well.

❌ Bad: One node that reads sensors, processes data, and controls motors  
✅ Good: Separate nodes for sensor reading, processing, and control

### 2. **Use Namespaces**
```cpp
namespace my_robot {
class SensorNode : public rclcpp::Node { /* ... */ };
}
```

### 3. **Const Correctness**
```cpp
void callback(const std_msgs::msg::String::SharedPtr msg) const
{
  // Mark as const if it doesn't modify member variables
}
```

### 4. **Initialize in Constructor**
```cpp
MyNode()
: Node("my_node"),
  count_(0),  // Initialize member variables
  rate_(10.0)
{
  // Constructor body
}
```

### 5. **Check for nullptr**
```cpp
if (msg != nullptr) {
  // Process message
}
```

### 6. **Use Quality of Service (QoS)**
```cpp
auto qos = rclcpp::QoS(rclcpp::KeepLast(10))
  .reliable()
  .durability_volatile();

publisher_ = this->create_publisher<MsgType>("topic", qos);
```

## Package Structure

```
my_package/
├── CMakeLists.txt
├── package.xml
├── include/
│   └── my_package/
│       └── my_node.hpp
├── src/
│   ├── my_node.cpp
│   └── main.cpp
├── launch/
│   └── my_launch.py
└── README.md
```

## CMakeLists.txt Template

```cmake
cmake_minimum_required(VERSION 3.8)
project(my_package)

# Compiler settings
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

# Executable
add_executable(my_node src/my_node.cpp)
ament_target_dependencies(my_node rclcpp std_msgs)

# Install
install(TARGETS my_node
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}/)

ament_package()
```

## package.xml Template

```xml
<?xml version="1.0"?>
<package format="3">
  <name>my_package</name>
  <version>0.1.0</version>
  <description>Package description</description>
  <maintainer email="you@email.com">Your Name</maintainer>
  <license>Apache-2.0</license>

  <buildtool_depend>ament_cmake</buildtool_depend>

  <depend>rclcpp</depend>
  <depend>std_msgs</depend>

  <export>
    <build_type>ament_cmake</build_type>
  </export>
</package>
```

## Debugging Tips

### 1. **Use ROS2 Command Line Tools**
```bash
ros2 node list              # See running nodes
ros2 topic list             # See active topics
ros2 topic echo /topic      # Monitor topic
ros2 service list           # See services
```

### 2. **Enable Debug Logging**
```bash
ros2 run my_package my_node --ros-args --log-level debug
```

### 3. **Use GDB**
```bash
gdb --args ros2 run my_package my_node
```

### 4. **Check Dependencies**
```bash
rosdep check my_package
rosdep install --from-paths src --ignore-src -y
```

## Next Steps

- Study the examples in `src/cpp_basics` and `src/cpp_intermediate`
- Create your own custom node
- Learn about custom messages and services
- Explore the simulation guide for robot-specific development
