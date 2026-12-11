import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource


def generate_launch_description():
    # les chemins pour acceder au fichiers de lancement

    gazebo_launch = os.path.join(get_package_share_directory('turtlebot3_gazebo'), 'launch', 'turtlebot3_house.launch.py')

    carto_launch = os.path.join(get_package_share_directory('turtlebot3_cartographer'),'launch','cartographer.launch.py')

    rviz_launch = os.path.join(get_package_share_directory('robmob_bringup'), 'launch', 'rviz.launch.py')

    teleop_launch = os.path.join(get_package_share_directory('my_teleop_joy'), 'launch', 'teleop.launch.py')



    # Lance successivement les differents chemins en allant automatiquement chercher les sources
    return LaunchDescription([
        IncludeLaunchDescription(PythonLaunchDescriptionSource(gazebo_launch)),
    
        IncludeLaunchDescription(PythonLaunchDescriptionSource(carto_launch),
        launch_arguments={'use_sim_time': 'true', 'use_rviz': 'false'}.items(),),

        IncludeLaunchDescription(PythonLaunchDescriptionSource(rviz_launch)),

        IncludeLaunchDescription(PythonLaunchDescriptionSource(teleop_launch)),
    ])