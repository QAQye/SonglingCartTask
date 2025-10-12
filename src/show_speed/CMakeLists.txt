cmake_minimum_required(VERSION 3.0.2)
project(show_speed)
## 查找 catkin 包
find_package(catkin REQUIRED COMPONENTS    
    roslaunch 
    roscpp 
    sensor_msgs
    std_msgs
    geometry_msgs
    tf2 
    tf2_ros
    ugv_sdk
    scout_msgs
)
## 声明 catkin 包
catkin_package()

## 包含头文件目录
include_directories(
  ${catkin_INCLUDE_DIRS}
)

## 声明可执行文件
add_executable(speed_node src/show_speed.cpp)

## 链接 ROS 库
target_link_libraries(speed_node
  ${catkin_LIBRARIES}
)
