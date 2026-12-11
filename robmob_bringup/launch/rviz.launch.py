import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    # Chemin vers la configuration voulue sauvegarder depuis rviz

    rviz_config = os.path.join(get_package_share_directory('robmob_bringup'), 'rviz', 'robmob.rviz')


    # Creation d'un noeuds utilisant la configue enregistré
    return LaunchDescription([
        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=['-d', rviz_config],          # charge ta config
            parameters=[{'use_sim_time': True}],    # temps de Gazebo
            output='screen',
        ),
    ])