from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    use_sim_time = LaunchConfiguration('use_sim_time')
    joy_dev = LaunchConfiguration('joy_dev')

    return LaunchDescription([
        DeclareLaunchArgument('use_sim_time', default_value='true'),
        DeclareLaunchArgument('joy_dev', default_value='/dev/input/js0'),

        # Lecture de la manette -> /joy
        Node(
            package='joy_linux',
            executable='joy_linux_node',
            name='joy_linux_node',
            output='screen',
            parameters=[{
                'dev': joy_dev,
                'deadzone': 0.05,
                'autorepeat_rate': 20.0,
                'use_sim_time': use_sim_time,
            }],
        ),

        # nœud : /joy -> /cmd_vel 
        Node(
            package='my_teleop_joy',
            executable='my_teleop_joy_node',
            name='teleop_joy',
            output='screen',
            parameters=[{
                'use_sim_time': use_sim_time,
                'require_enable_button': True,  
                'enable_button': 0,
                'axis_linear': 1,
                'axis_angular': 0,
                'scale_linear': 0.15,         
                'scale_angular': 0.6,
            }],
        ),
    ])
