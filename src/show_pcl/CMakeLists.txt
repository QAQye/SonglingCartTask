cmake_minimum_required(VERSION 3.0.2)
project(show_pcl)

# 查找catkin依赖
find_package(catkin REQUIRED COMPONENTS
  roscpp
  pcl_ros
  pcl_conversions
  sensor_msgs
)

# 查找PCL依赖
find_package(PCL REQUIRED)

catkin_package()

include_directories(
  ${catkin_INCLUDE_DIRS}
  ${PCL_INCLUDE_DIRS}
)

add_executable(pcl src/pcl.cpp)

target_link_libraries(pcl
  ${catkin_LIBRARIES}
  ${PCL_LIBRARIES}
)

add_definitions(${PCL_DEFINITIONS})
