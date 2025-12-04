# ROS2 Simulation Guide

Learn how to create and simulate robots using URDF and Gazebo with ROS2.

## What is Simulation?

Robot simulation allows you to:
- Test algorithms before deploying to real hardware
- Develop in parallel with hardware development
- Test dangerous or expensive scenarios safely
- Reproduce bugs consistently

## Gazebo Simulator

**Gazebo** is a powerful 3D robotics simulator that integrates with ROS2.

**Features:**
- Realistic physics simulation
- Sensor simulation (cameras, lidar, IMU, etc.)
- Multiple robot support
- Plugin system for custom functionality

## URDF (Unified Robot Description Format)

URDF is an XML format for describing robot models.

### Basic URDF Structure

```xml
<robot name="my_robot">
  <!-- Links (rigid bodies) -->
  <link name="base_link">
    <visual>       <!-- How it looks -->
    <collision>    <!-- For collision detection -->
    <inertial>     <!-- Mass and inertia -->
  </link>
  
  <!-- Joints (connections between links) -->
  <joint name="my_joint" type="revolute">
    <parent link="base_link"/>
    <child link="other_link"/>
    <axis xyz="0 0 1"/>
  </joint>
</robot>
```

### URDF Components

#### 1. **Links**

Links represent rigid bodies (robot parts).

**Visual Component:**
```xml
<visual>
  <geometry>
    <box size="0.6 0.4 0.2"/>  <!-- Width, Length, Height -->
  </geometry>
  <material name="blue">
    <color rgba="0.2 0.2 0.8 1.0"/>  <!-- Red, Green, Blue, Alpha -->
  </material>
</visual>
```

**Collision Component:**
```xml
<collision>
  <geometry>
    <!-- Usually same as visual, but can be simplified -->
    <box size="0.6 0.4 0.2"/>
  </geometry>
</collision>
```

**Inertial Component:**
```xml
<inertial>
  <mass value="5.0"/>  <!-- in kg -->
  <inertia ixx="0.1" ixy="0.0" ixz="0.0"
           iyy="0.1" iyz="0.0" izz="0.1"/>
</inertial>
```

#### 2. **Joints**

Joints connect links and define their motion.

**Joint Types:**
- **Fixed** - No movement
- **Revolute** - Rotation with limits
- **Continuous** - Unlimited rotation (wheels)
- **Prismatic** - Linear motion (like a piston)
- **Floating** - 6 degrees of freedom
- **Planar** - 2D motion

**Example - Wheel Joint:**
```xml
<joint name="left_wheel_joint" type="continuous">
  <parent link="base_link"/>
  <child link="left_wheel"/>
  <origin xyz="-0.15 0.225 0" rpy="0 0 0"/>
  <axis xyz="0 1 0"/>  <!-- Rotation around Y axis -->
</joint>
```

#### 3. **Geometries**

**Primitive Shapes:**
```xml
<box size="1 1 1"/>
<cylinder radius="0.1" length="0.5"/>
<sphere radius="0.1"/>
```

**Mesh Files:**
```xml
<mesh filename="package://my_robot/meshes/chassis.stl" scale="1 1 1"/>
```

### Gazebo-Specific Tags

Add Gazebo properties to your URDF:

```xml
<gazebo reference="link_name">
  <material>Gazebo/Blue</material>
  <mu1>0.2</mu1>  <!-- Friction coefficients -->
  <mu2>0.2</mu2>
</gazebo>
```

## Gazebo Plugins

Plugins add functionality to your robot in simulation.

### Differential Drive Plugin

For two-wheeled robots:

```xml
<gazebo>
  <plugin name="diff_drive" filename="libgazebo_ros_diff_drive.so">
    <update_rate>50</update_rate>
    <left_joint>left_wheel_joint</left_joint>
    <right_joint>right_wheel_joint</right_joint>
    <wheel_separation>0.45</wheel_separation>
    <wheel_diameter>0.2</wheel_diameter>
    <command_topic>cmd_vel</command_topic>
    <odometry_topic>odom</odometry_topic>
  </plugin>
</gazebo>
```

This plugin:
- Subscribes to `/cmd_vel` (velocity commands)
- Publishes to `/odom` (odometry)
- Simulates wheel physics

### Camera Plugin

```xml
<gazebo reference="camera_link">
  <sensor type="camera" name="camera1">
    <update_rate>30.0</update_rate>
    <camera>
      <horizontal_fov>1.3962634</horizontal_fov>
      <image>
        <width>800</width>
        <height>600</height>
      </image>
    </camera>
    <plugin name="camera_controller" filename="libgazebo_ros_camera.so">
      <camera_name>camera1</camera_name>
      <image_topic>camera/image_raw</image_topic>
      <camera_info_topic>camera/camera_info</camera_info_topic>
    </plugin>
  </sensor>
</gazebo>
```

### Lidar Plugin

```xml
<gazebo reference="lidar_link">
  <sensor type="ray" name="laser">
    <pose>0 0 0 0 0 0</pose>
    <update_rate>10</update_rate>
    <ray>
      <scan>
        <horizontal>
          <samples>720</samples>
          <resolution>1</resolution>
          <min_angle>-1.570796</min_angle>
          <max_angle>1.570796</max_angle>
        </horizontal>
      </scan>
      <range>
        <min>0.10</min>
        <max>30.0</max>
      </range>
    </ray>
    <plugin name="gazebo_ros_laser" filename="libgazebo_ros_ray_sensor.so">
      <topic_name>/scan</topic_name>
    </plugin>
  </sensor>
</gazebo>
```

## Robot State Publisher

The **robot_state_publisher** node publishes TF transforms based on your URDF.

**Launch Example:**
```python
from launch_ros.actions import Node

robot_state_publisher = Node(
    package='robot_state_publisher',
    executable='robot_state_publisher',
    parameters=[{'robot_description': robot_description}]
)
```

## Visualization with RViz

**RViz** is ROS2's visualization tool.

**Launch RViz:**
```bash
rviz2
```

**Common DisplayTypes:**
- **RobotModel** - Show the URDF model
- **TF** - Show coordinate frames
- **LaserScan** - Visualize lidar data
- **Image** - Display camera images
- **Map** - Show navigation maps

## Controlling the Robot

### Velocity Commands

Send twist messages to move the robot:

```bash
ros2 topic pub /cmd_vel geometry_msgs/msg/Twist \
  "{linear: {x: 0.5, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 0.3}}" \
  --rate 10
```

**In C++:**
```cpp
auto twist = geometry_msgs::msg::Twist();
twist.linear.x = 0.5;   // Forward velocity (m/s)
twist.angular.z = 0.3;  // Rotational velocity (rad/s)
cmd_vel_pub_->publish(twist);
```

### Teleoperation

Use keyboard to control the robot:

```bash
ros2 run teleop_twist_keyboard teleop_twist_keyboard
```

## Setting Up GUI for WSL

### VcXsrv Setup (Windows 10)

1. Download and install [VcXsrv](https://sourceforge.net/projects/vcxsrv/)
2. Run XLaunch:
   - Display number: 0
   - Start no client
   - Disable access control ✓

3. In WSL, add to `~/.bashrc`:
```bash
export DISPLAY=$(cat /etc/resolv.conf | grep nameserver | awk '{print $2}'):0
export LIBGL_ALWAYS_INDIRECT=0
```

4. Test with:
```bash
xclock  # Should open a clock window
```

### WSLg (Windows 11)

Windows 11 has WSLg built-in - GUI apps should work out of the box!

If issues occur:
```bash
wsl --update
wsl --shutdown
# Restart WSL
```

## Building a Simple Robot

### Step 1: Create URDF

See `src/simple_robot/urdf/simple_robot.urdf` for a complete example.

### Step 2: Create Launch File

```python
import os
from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    urdf_file = os.path.join(
        get_package_share_directory('my_robot'),
        'urdf', 'robot.urdf')
    
    with open(urdf_file, 'r') as f:
        robot_description = f.read()
    
    return LaunchDescription([
        Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            parameters=[{'robot_description': robot_description}]
        )
    ])
```

### Step 3: Visualize in RViz

```bash
ros2 launch my_robot robot.launch.py
rviz2
```

In RViz:
1. Add → RobotModel
2. Set Fixed Frame to "base_link"

### Step 4: Spawn in Gazebo

```bash
ros2 launch my_robot gazebo.launch.py
```

## Advanced Topics

### Custom Worlds

Create custom Gazebo worlds:

```xml
<?xml version="1.0"?>
<sdf version="1.6">
  <world name="my_world">
    <include>
      <uri>model://sun</uri>
    </include>
    <include>
      <uri>model://ground_plane</uri>
    </include>
    <!-- Add obstacles, buildings, etc. -->
  </world>
</sdf>
```

### Xacro for Modular URDFs

**Xacro** adds macros and variables to URDF:

```xml
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="robot">
  <xacro:property name="wheel_radius" value="0.1"/>
  
  <xacro:macro name="wheel" params="prefix">
    <link name="${prefix}_wheel">
      <visual>
        <geometry>
          <cylinder radius="${wheel_radius}" length="0.05"/>
        </geometry>
      </visual>
    </link>
  </xacro:macro>
  
  <xacro:wheel prefix="left"/>
  <xacro:wheel prefix="right"/>
</robot>
```

Process xacro files:
```bash
xacro robot.urdf.xacro > robot.urdf
```

## Debugging Simulation Issues

### Robot Falls Through Ground
- Check collision geometries
- Verify inertial properties
- Ensure mass > 0

### Robot Doesn't Move
- Check joint types (should be `continuous` for wheels)
- Verify plugin configuration
- Check topic names: `ros2 topic list`

### Poor Performance
- Simplify collision geometries
- Reduce sensor update rates
- Lower mesh polygon counts

## Next Steps

1. Study the `simple_robot` package
2. Modify the URDF to add sensors
3. Create custom controller nodes
4. Experiment with different Gazebo worlds
5. Learn about Navigation2 for autonomous navigation

## Resources

- [URDF Tutorial](http://wiki.ros.org/urdf/Tutorials)
- [Gazebo Tutorials](https://gazebosim.org/docs)
- [ROS2 + Gazebo Integration](https://github.com/ros-simulation/gazebo_ros_pkgs)
