cmake_minimum_required(VERSION 3.0.2)
project(show_img)

# 指定 OpenCV 的路径（可根据实际情况修改）
set(OpenCV_DIR /usr/share/OpenCV) 

# 查找 catkin 依赖的包
find_package(catkin REQUIRED COMPONENTS
  roscpp
  OpenCV
  cv_bridge
  image_transport
)

# 声明 catkin 包
catkin_package()

# 包含头文件路径
include_directories(
  ${catkin_INCLUDE_DIRS}
)

# 生成可执行文件（将 src/show_img.cpp 编译为 image_node 节点）
add_executable(image_node src/show_img.cpp)

# 链接 ROS 与 OpenCV 库
target_link_libraries(image_node
  ${catkin_LIBRARIES}
)
