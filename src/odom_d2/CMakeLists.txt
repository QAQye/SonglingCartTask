cmake_minimum_required(VERSION 2.8.3)
project(odom_d2)

add_compile_options(-std=c++11)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  nav_msgs
  roslaunch 
  sensor_msgs
  std_msgs
  geometry_msgs
  tf2 
  tf2_ros
  ugv_sdk
  scout_msgs
)

catkin_package()

include_directories(
  ${catkin_INCLUDE_DIRS}
)

add_executable(odom_d2 src/odom_d2.cpp)
target_link_libraries(odom_d2 ${catkin_LIBRARIES})
