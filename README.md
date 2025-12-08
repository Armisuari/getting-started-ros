# ROS2 Getting Started Guide

A hands-on learning workspace for ROS2 (Robot Operating System 2) using WSL Ubuntu 24.04, ROS2 Jazzy, and C++.

## 📋 Prerequisites

- **Windows 10/11** with WSL2 enabled
- **Ubuntu 24.04** installed in WSL
- **ROS2 Jazzy** (installed via setup_ros2.sh)
- **Gazebo Harmonic** (installed via setup_gazebo.sh)

## 🚀 Quick Start

### 1. Install ROS2 Jazzy

```bash
cd /mnt/d/Learn\ Robotics/getting-started-ros2
chmod +x setup_ros2.sh
./setup_ros2.sh
```

After installation, restart your terminal or run:
```bash
source ~/.bashrc
```

Verify installation:
```bash
ros2 --version
```

### 2. Install Gazebo (for simulation)

```bash
chmod +x setup_gazebo.sh
./setup_gazebo.sh
```

### 3. Build the Workspace

```bash
cd /mnt/d/Learn\ Robotics/getting-started-ros2
source /opt/ros/jazzy/setup.bash
colcon build
source install/setup.bash
```

## 📦 Packages Overview

### 1. **cpp_basics** - Fundamental Pub/Sub Pattern
Basic publisher and subscriber examples in C++.

**Nodes:**
- `talker` - Publishes "Hello World" messages
- `listener` - Subscribes and prints messages
- `number_publisher` - Publishes integer values

**Run Example:**
```bash
# Terminal 1: Start publisher
ros2 run cpp_basics talker

# Terminal 2: Start subscriber
ros2 run cpp_basics listener
```

### 2. **cpp_intermediate** - Services & Parameters
Advanced ROS2 concepts including services and parameters.

**Nodes:**
- `add_two_ints_server` - Service that adds two numbers
- `add_two_ints_client` - Client to call the service
- `parameter_node` - Demonstrates parameter usage

**Run Service Example:**
```bash
# Terminal 1: Start service server
ros2 run cpp_intermediate add_two_ints_server

# Terminal 2: Call the service
ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 5, b: 7}"

# Or use the client:
ros2 run cpp_intermediate add_two_ints_client 10 20
```

**Run Parameter Example:**
```bash
# Terminal 1: Start parameter node
ros2 run cpp_intermediate parameter_node

# Terminal 2: Change parameters
ros2 param set /parameter_node my_string "New value!"
ros2 param set /parameter_node my_int 999
```

**Run with Launch File:**
```bash
ros2 launch cpp_intermediate demo_launch.py
```

### 3. **simple_robot** - Gazebo Simulation
A simple two-wheeled robot with Gazebo simulation.

**Components:**
- URDF robot model (chassis + 2 wheels + caster)
- Gazebo integration
- Robot controller node

**Run Simulation:**
```bash
# Launch Gazebo with robot (requires X server on Windows)
ros2 launch simple_robot gazebo_launch.py

# In another terminal, control the robot:
ros2 run simple_robot robot_controller

# Or manually send velocity commands:
ros2 topic pub /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.5}, angular: {z: 0.3}}" --rate 10
```

## 🔧 Essential ROS2 Commands

### Node Management
```bash
ros2 node list                    # List running nodes
ros2 node info /node_name         # Get node information
```

### Topic Commands
```bash
ros2 topic list                   # List all topics
ros2 topic echo /topic_name       # Print topic messages
ros2 topic info /topic_name       # Get topic information
ros2 topic hz /topic_name         # Check publishing rate
ros2 topic pub /topic ...         # Publish to a topic
```

### Service Commands
```bash
ros2 service list                 # List all services
ros2 service call /service ...    # Call a service
ros2 service type /service_name   # Get service type
```

### Parameter Commands
```bash
ros2 param list                   # List all parameters
ros2 param get /node param_name   # Get parameter value
ros2 param set /node param_name value  # Set parameter
```

### Building & Running
```bash
colcon build                      # Build all packages
colcon build --packages-select pkg_name  # Build specific package
source install/setup.bash         # Source the workspace
```

## 🖥️ GUI Setup for WSL (Required for Gazebo)

To run graphical applications like Gazebo and RViz on WSL, you need an X server:

### Option 1: VcXsrv (Free)
1. Download and install [VcXsrv](https://sourceforge.net/projects/vcxsrv/)
2. Run XLaunch with default settings
3. In WSL, add to `~/.bashrc`:
```bash
export DISPLAY=$(cat /etc/resolv.conf | grep nameserver | awk '{print $2}'):0
export LIBGL_ALWAYS_INDIRECT=0
```

### Option 2: WSLg (Windows 11)
Windows 11 includes WSLg for native GUI support - should work out of the box!

## 📚 Learning Path

1. **Start with Basics** (`cpp_basics` package)
   - Understand nodes, topics, messages
   - Run talker/listener example
   - Experiment with number_publisher

2. **Move to Intermediate** (`cpp_intermediate` package)
   - Learn services for request/response
   - Understand parameters for configuration
   - Use launch files to start multiple nodes

3. **Simulation** (`simple_robot` package)
   - Understand URDF robot descriptions
   - Run Gazebo simulation
   - Control robot with velocity commands

4. **Explore Further**
   - Create your own custom messages
   - Build action servers for long-running tasks
   - Implement autonomous navigation

## 🔍 Troubleshooting

### Build Errors
```bash
# Clean and rebuild
rm -rf build install log
colcon build
```

### Source Not Found
Make sure to source the workspace in every new terminal:
```bash
source /opt/ros/jazzy/setup.bash
source install/setup.bash
```

### Gazebo Won't Start
- Ensure X server is running on Windows
- Check DISPLAY variable: `echo $DISPLAY`
- Try: `export LIBGL_ALWAYS_INDIRECT=0`

## 📖 Additional Resources

- [ROS2 Documentation](https://docs.ros.org/en/jazzy/)
- [ROS2 Tutorials](https://docs.ros.org/en/jazzy/Tutorials.html)
- [Gazebo Documentation](https://gazebosim.org/docs)

## 🎯 Next Steps

- Check out `docs/ros2_concepts.md` for in-depth conceptual explanations
- Read `docs/cpp_development.md` for C++ best practices
- See `docs/simulation_guide.md` for advanced simulation topics

Happy learning! 🤖
