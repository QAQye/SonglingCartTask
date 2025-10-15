#include <ros/ros.h>
// PCL（Point Cloud Library）相关的头文件
#include <sensor_msgs/PointCloud2.h>              // ROS中点云消息类型
#include <pcl_conversions/pcl_conversions.h>      // ROS与PCL数据类型互转的函数
#include <pcl/point_cloud.h>                      // PCL点云数据结构
#include <pcl/point_types.h>                      // PCL点类型定义
#include <pcl/visualization/cloud_viewer.h>       // PCL可视化模块
#include <pcl_ros/point_cloud.h>                  // ROS中PCL点云支持库
#include <pcl/sample_consensus/ransac.h>          // RANSAC算法（随机采样一致性算法）
#include <pcl/sample_consensus/sac_model_plane.h> // RANSAC平面模型
#include <Eigen/Core>                             // Eigen矩阵库（PCL底层依赖）
#include <iostream>

using namespace std;

// 创建一个全局PCL可视化窗口（指针类型）
boost::shared_ptr<pcl::visualization::PCLVisualizer> viewer1(
    new pcl::visualization::PCLVisualizer("realsense pcl"));

// 定义点云类型简写（只包含XYZ坐标）
typedef pcl::PointCloud<pcl::PointXYZ> PointCloud;

// ==================== 回调函数 ====================
// 当ROS订阅到新的点云消息时，会自动调用该函数
void cloud_cb(const sensor_msgs::PointCloud2ConstPtr &input)
{
  // 1️ 声明一个PCL格式的点云指针（原始数据）
  pcl::PCLPointCloud2 *cloud = new pcl::PCLPointCloud2;
  pcl::PCLPointCloud2ConstPtr cloudPtr(cloud);

  // 2️ 将ROS点云消息（sensor_msgs::PointCloud2）转换为PCL格式
  pcl_conversions::toPCL(*input, *cloud);

  // 3️ 再将ROS点云转换为可直接操作的 pcl::PointCloud<pcl::PointXYZRGB>
  pcl::PointCloud<pcl::PointXYZRGB>::Ptr cloud1(new pcl::PointCloud<pcl::PointXYZRGB>);
  pcl::fromROSMsg(*input, *cloud1);

  // 4️ 设置PCL可视化窗口背景为黑色
  viewer1->setBackgroundColor(0, 0, 0);

  // 5️ 每次回调时，移除之前显示的所有点云，防止重叠显示
  viewer1->removeAllPointClouds();

  // 6️ 设置颜色映射方式
  // 使用点云中“z”轴的值（深度）作为颜色渐变依据
  pcl::visualization::PointCloudColorHandlerGenericField<pcl::PointXYZRGB> rgb(cloud1, "z");

  // 7️ 将点云添加进PCL窗口并命名为“realsense pcl”
  viewer1->addPointCloud(cloud1, rgb, "realsense pcl");

  // 8️ 更新显示（在已存在的窗口中刷新点云）
  viewer1->updatePointCloud(cloud1, rgb, "realsense pcl");

  // 9️ 设置点大小
  viewer1->setPointCloudRenderingProperties(
      pcl::visualization::PCL_VISUALIZER_POINT_SIZE, 1, "realsense pcl");

  // 10 刷新一次窗口（0.001秒）
  // 若用spin()则会阻塞线程，这里spinOnce非阻塞，适合ROS订阅循环
  viewer1->spinOnce(0.001);
}

// ==================== 主函数 ====================
int main(int argc, char **argv)
{
  // 初始化ROS节点，节点名为 "pcl"
  ros::init(argc, argv, "pcl");

  // 创建节点句柄（NodeHandle），用于与ROS系统交互
  ros::NodeHandle nh;

  // 创建一个订阅者，订阅主题 "/rslidar_points"
  // 当有新点云消息发布时，自动调用 cloud_cb 回调函数
  ros::Subscriber sub = nh.subscribe("/rslidar_points", 10, cloud_cb);

  // 循环等待回调函数执行（保持节点运行）
  ros::spin();
}
