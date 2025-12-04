import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    """
    Launch file to spawn the simple robot in Gazebo
    
    This launch file:
    1. Starts Gazebo simulator
    2. Loads the robot URDF
    3. Spawns the robot in the simulation
    4. Starts robot_state_publisher for TF transforms
    """
    
    # Get the package directory
    pkg_simple_robot = get_package_share_directory('simple_robot')
    
    # Path to the URDF file
    urdf_file = os.path.join(pkg_simple_robot, 'urdf', 'simple_robot.urdf')
    
    # Read the URDF file
    with open(urdf_file, 'r') as infp:
        robot_description = infp.read()
    
    # Robot State Publisher - publishes the robot's state to tf
    robot_state_publisher_node = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='screen',
        parameters=[{
            'robot_description': robot_description,
            'use_sim_time': True
        }]
    )
    
    # Gazebo launch (this starts the Gazebo simulator)
    gazebo = IncludeLaunchDescription(
        PathJoinSubstitution([
            FindPackageShare('ros_gz_sim'),
            'launch',
            'gz_sim.launch.py'
        ]),
        launch_arguments={
            'gz_args': '-r empty.sdf'
        }.items()
    )
    
    # Spawn the robot entity in Gazebo
    spawn_entity = Node(
        package='ros_gz_sim',
        executable='create',
        arguments=[
            '-name', 'simple_robot',
            '-topic', 'robot_description',
            '-z', '0.2'  # Spawn slightly above ground
        ],
        output='screen'
    )
    
    return LaunchDescription([
        gazebo,
        robot_state_publisher_node,
        spawn_entity
    ])
