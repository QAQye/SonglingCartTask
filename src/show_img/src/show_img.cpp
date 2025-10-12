#include <ros/ros.h>
// ROS 中专门为图像设计的消息传输接口。
#include <image_transport/image_transport.h>
// OpenCV 的显示/窗口接口
#include <opencv2/highgui/highgui.hpp>
// 因为ROS发布的图像数据不能被opencv所处理，所以需要引入cv_bridge进行数据转换
#include <cv_bridge/cv_bridge.h>
// 全局 cv::Mat 用来暂存图像
cv::Mat image;
// 深度图
void depthImageCallback(const sensor_msgs::ImageConstPtr &msg)
{
  ROS_INFO_STREAM("Get Msg");
  try
  {
    // sensor_msgs::Image 转为 OpenCV，
    // 但以共享内存方式（不拷贝数据）；
    // "16UC1" 表示期望的 OpenCV 编码/类型是 16-bit unsigned single-channel（典型深度相机原始深度为 16UC1，单位通常是毫米）。
    image = cv_bridge::toCvShare(msg, "16UC1")->image;
    cv::imshow("depthImageView", image);
  }
  catch (cv_bridge::Exception &e)
  {
    ROS_ERROR("Could not convert from '%s' to '16UC1'.", msg->encoding.c_str());
  }
//   OpenCV 的事件处理函数（必须调用，否则窗口不会刷新；并且允许键盘中断）这里 1 毫秒，表示非阻塞。
  cv::waitKey(1);
}
void colorImageCallback(const sensor_msgs::ImageConstPtr &msg)
{
  ROS_INFO_STREAM("Get Msg");
  try
  {
    image = cv_bridge::toCvShare(msg, "bgr8")->image;
    cv::imshow("colorImageView", image);
  }
  catch (cv_bridge::Exception &e)
  {
    ROS_ERROR("Could not convert from '%s' to 'bgr8'.", msg->encoding.c_str());
  }
  cv::waitKey(1);
}
 
int main(int argc, char **argv)
{
  ros::init(argc, argv, "image_node");
  ros::NodeHandle nh;
  cv::namedWindow("depthImageView");
  cv::namedWindow("colorImageView");
//   自动处理图像的压缩与传输方式；在底层选择最合适的传输插件（raw、compressed、theora 等）；提供统一接口去发布和订阅图像。
  image_transport::ImageTransport it(nh);
  image_transport::Subscriber depthSub = it.subscribe("/camera/depth/image_rect_raw", 1, depthImageCallback);
  image_transport::Subscriber colorSub = it.subscribe("/camera/color/image_raw", 1, colorImageCallback);
  ros::spin();
  cv::waitKey(0);
  return 0;
}