# ROS2 Core Concepts

This document explains the fundamental concepts of ROS2 to help you understand how robotic systems are built.

## What is ROS2?

ROS2 (Robot Operating System 2) is a flexible framework for writing robot software. It's a collection of tools, libraries, and conventions that aim to simplify the task of creating complex and robust robot behavior across a wide variety of robotic platforms.

## Core Concepts

### 1. Nodes

**Nodes** are the basic building blocks of ROS2 applications. Each node is a separate process that performs a specific task.

**Characteristics:**
- Nodes are independent and modular
- Each node should do one thing well
- Nodes communicate with each other via topics, services, or actions

**Example:** In our workspace:
- `talker` is a node that publishes messages
- `listener` is a node that subscribes to messages
- Each runs independently and can be started/stopped separately

**Creating a Node in C++:**
```cpp
class MyNode : public rclcpp::Node
{
public:
  MyNode() : Node("my_node_name") {
    RCLCPP_INFO(this->get_logger(), "Node started!");
  }
};
```

### 2. Topics

**Topics** are named buses over which nodes exchange messages. This is a **publish/subscribe pattern**.

**Characteristics:**
- One-to-many communication (one publisher, multiple subscribers)
- Asynchronous (fire and forget)
- Used for continuous data streams (sensor data, robot state, etc.)

**Example:** The `talker` node publishes to the `/chatter` topic, and `listener` subscribes to it.

**Message Flow:**
```
[Talker Node] --publishes--> [/chatter topic] --subscribes--> [Listener Node]
```

**Common Topic Types:**
- `std_msgs/String` - Text messages
- `geometry_msgs/Twist` - Velocity commands
- `sensor_msgs/LaserScan` - Laser scanner data
- `sensor_msgs/Image` - Camera images

### 3. Messages

**Messages** are the data structures used to communicate via topics.

**Standard Message Types:**
- Defined in packages like `std_msgs`, `geometry_msgs`, `sensor_msgs`
- You can also create custom messages

**Example - std_msgs/String:**
```
string data
```

**Example - geometry_msgs/Twist:**
```
Vector3 linear  # Linear velocity (x, y, z)
Vector3 angular # Angular velocity (x, y, z)
```

### 4. Services

**Services** implement a **request/response pattern** - like a function call.

**Characteristics:**
- Synchronous communication (client waits for response)
- One-to-one communication
- Used for occasional actions (trigger a behavior, get current state, etc.)

**Difference from Topics:**
- Topics: Continuous, one-way data stream
- Services: Occasional, two-way request/response

**Example:** Our `add_two_ints` service:
```
Request:  {a: 5, b: 7}
Response: {sum: 12}
```

**Service Flow:**
```
[Client Node] --request--> [Service Server] --response--> [Client Node]
```

### 5. Actions

**Actions** are used for **long-running tasks** with feedback.

**Characteristics:**
- Can be preempted (canceled)
- Provide feedback during execution
- Return a final result when complete

**Example Use Cases:**
- Navigate to a goal location (with progress feedback)
- Pick up an object (with each step reported)
- Charge battery (with percentage updates)

**Action Components:**
1. **Goal** - What you want to achieve
2. **Feedback** - Progress updates
3. **Result** - Final outcome

### 6. Parameters

**Parameters** are configuration values for nodes that can be changed at runtime.

**Characteristics:**
- Each node can have multiple parameters
- Can be set from command line, launch files, or programmatically
- Support various types (bool, int, double, string, arrays)

**Example:** Our `parameter_node`:
```bash
# Get parameter
ros2 param get /parameter_node my_string

# Set parameter
ros2 param set /parameter_node my_string "New value"
```

**Declaring Parameters in C++:**
```cpp
this->declare_parameter<std::string>("my_string", "default_value");
auto value = this->get_parameter("my_string").as_string();
```

### 7. Launch Files

**Launch files** allow you to start multiple nodes with specific configurations.

**Benefits:**
- Start entire robot systems with one command
- Configure parameters and remappings
- Set up node relationships

**Example:**
```python
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(package='cpp_basics', executable='talker'),
        Node(package='cpp_basics', executable='listener'),
    ])
```

## Communication Patterns Summary

| Pattern | Use Case | Direction | Timing |
|---------|----------|-----------|--------|
| **Topic** | Sensor data, state updates | One-way | Async |
| **Service** | Trigger actions, queries | Two-way | Sync |
| **Action** | Long tasks with feedback | Two-way | Async |

## ROS2 Graph Visualization

Your ROS2 system forms a graph where nodes are connected via topics/services:

```
     [Camera Node]
          |
          | publishes image
          |
          v
     [/camera/image] topic
          |
          | subscribes
          |
          v
   [Image Processor]
          |
          | calls service
          |
          v
  [Object Detector Service]
```

**Visualize live:**
```bash
rqt_graph  # Graphical view of running nodes and topics
```

## The ROS2 Build System: Colcon

**Colcon** is the build tool for ROS2. It:
- Builds C++ and Python packages
- Manages dependencies between packages
- Creates setup scripts for the environment

**Common Commands:**
```bash
colcon build                      # Build all packages
colcon build --packages-select pkg  # Build one package
source install/setup.bash         # Source the workspace
```

## Quality of Service (QoS)

ROS2 introduces **QoS policies** to control communication reliability:

- **Reliable** - Guarantees delivery (like TCP)
- **Best Effort** - May lose messages (like UDP)
- **History** - How many messages to keep
- **Durability** - Deliver to late-joining subscribers

**Example:**
```cpp
auto qos = rclcpp::QoS(rclcpp::KeepLast(10));  // Keep last 10 messages
publisher_ = this->create_publisher<std_msgs::msg::String>("topic", qos);
```

## TF (Transform) System

**TF** manages coordinate transformations between different parts of the robot.

**Purpose:**
- Track where robot parts are relative to each other
- Essential for sensors, manipulation, navigation

**Example:** Knowing where the camera is relative to the robot base.

## Key Takeaways

1. **Nodes** are independent processes that do specific tasks
2. **Topics** for continuous data streams (pub/sub)
3. **Services** for request/response queries
4. **Actions** for long-running tasks with feedback
5. **Parameters** for runtime configuration
6. **Launch files** to start multiple nodes together
7. **Colcon** to build your workspace

## Next Steps

- Experiment with the examples in `cpp_basics` and `cpp_intermediate`
- Try modifying parameters while nodes are running
- Visualize the node graph with `rqt_graph`
- Read the C++ development guide in `docs/cpp_development.md`
