// 包含 ROS 节点、日志、话题 API（ros::init, ros::NodeHandle, ros::spin() 等）。
#include "ros/ros.h"
// 自定义消息类型头文件。
// 这个头是由 scout_msgs 包在编译时生成的，
// 包含消息结构体（字段名、类型）。
#include "scout_msgs/ScoutStatus.h"
#include <iostream>
using namespace std;
 
void read(const scout_msgs::ScoutStatus::ConstPtr &msg)
{
 
    cout << "linear_velocity=" << msg->linear_velocity << "   angular_velocity=" << msg->angular_velocity << endl;
}
 
int main(int argc, char **argv)
{

    // 初始化ros节点
    ros::init(argc, argv, "speed_node"); 
    // 创建节点句柄，用于创建订阅、发布、读取参数等。
    ros::NodeHandle n;
    ros::Subscriber sub;
    // /scout_status它是由底盘驱动节点（底层控制程序）定期发布的，用来实时汇报小车的运行状态。
    sub = n.subscribe("/scout_status", 1, read);
    //  进入事件循环
    ros::spin();
 
    return 0;
}