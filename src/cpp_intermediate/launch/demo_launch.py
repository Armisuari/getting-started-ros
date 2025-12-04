from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    """
    Launch file to start multiple nodes simultaneously
    
    This demonstrates how to use launch files to start multiple nodes at once,
    which is more convenient than starting each node in a separate terminal.
    """
    return LaunchDescription([
        # Launch the talker node from cpp_basics package
        Node(
            package='cpp_basics',
            executable='talker',
            name='talker',
            output='screen',
        ),
        
        # Launch the listener node from cpp_basics package
        Node(
            package='cpp_basics',
            executable='listener',
            name='listener',
            output='screen',
        ),
        
        # Launch the parameter node from cpp_intermediate package
        Node(
            package='cpp_intermediate',
            executable='parameter_node',
            name='parameter_node',
            output='screen',
            parameters=[
                {'my_string': 'Launched with custom value!'},
                {'my_int': 100},
                {'my_double': 2.718}
            ]
        ),
    ])
