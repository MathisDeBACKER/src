cmake_minimum_required(VERSION 3.8)
project(my_teleop_joy)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()


find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(my_teleop_joy_node src/my_teleop_joy_node.cpp)
ament_target_dependencies(my_teleop_joy_node rclcpp sensor_msgs geometry_msgs)

install(TARGETS
  my_teleop_joy_node
  DESTINATION lib/${PROJECT_NAME})

# Installe le dossier launch (sinon ros2 launch ne trouve pas le fichier)
install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})

ament_package()
