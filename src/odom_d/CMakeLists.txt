cmake_minimum_required(VERSION 2.8.3)
project(odom_d)

add_compile_options(-std=c++11)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  nav_msgs
)

catkin_package()

include_directories(
  ${catkin_INCLUDE_DIRS}
)

add_executable(odom_d src/odom_d.cpp)
target_link_libraries(odom_d ${catkin_LIBRARIES})
