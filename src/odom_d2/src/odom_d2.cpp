#include "ros/ros.h"
#include "nav_msgs/Odometry.h"
#include "scout_msgs/ScoutStatus.h"
#include <cmath>
using namespace std;
double v = 0.0, w = 0.0;
double x_vel = 0.0, y_vel = 0.0;   // 速度积分得到的位置
double theta = 0.0;               // 航向
ros::Time last_time;
bool first_vel_msg = true;
double disp_by_velocity = 0.0;    // 欧式直线位移（速度积分得到的当前位置到起点）
double start_x_odom = 0.0, start_y_odom = 0.0;
bool odom_start_set = false;
double disp_by_odom = 0.0;        // 从 /odom 起点到当前的直线位移

// 速度回调：用速度积分更新 x_vel,y_vel,theta，并累加路径长度
void velCallback(const scout_msgs::ScoutStatus::ConstPtr &msg)
{
    // 根据你实际消息字段调整
    v = msg->linear_velocity;
    w = msg->angular_velocity;
    ros::Time now = msg->header.stamp.isZero() ? ros::Time::now() : msg->header.stamp;
    if (!first_vel_msg)
    {
        double dt = (now - last_time).toSec();
        if (dt > 0 && dt < 1.0) // 防止异常大 dt
        {
            // 更新位姿（欧拉积分）
            x_vel += v * cos(theta) * dt;
            y_vel += v * sin(theta) * dt;
            theta += w * dt;
            // ROS_INFO("v: %.3f  | x: %.3f m| y: %.3f m",
            //      v,x_vel, y_vel);
            // 欧式位移（当前速度积分位置到起点）
            disp_by_velocity = sqrt(x_vel*x_vel+y_vel*y_vel);
        }
    }
    else
    {
        // ROS_INFO("-----------------3-----------------");
        // ROS_INFO("v = %.3f", v);
        first_vel_msg = false;
    }
    last_time = now;
}

// /odom 回调：记录起点并计算直线位移（起点->当前）
void odomCallback(const nav_msgs::Odometry::ConstPtr &msg)
{
    double ox = msg->pose.pose.position.x;
    double oy = msg->pose.pose.position.y;

    if (!odom_start_set)
    {
        start_x_odom = ox;
        start_y_odom = oy;
        odom_start_set = true;
    }
    double dx = ox - start_x_odom;
    double dy = oy - start_y_odom;
    disp_by_odom = sqrt(dx*dx + dy*dy);
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "odom_d2");
    ros::NodeHandle nh;

    ros::Subscriber s1 = nh.subscribe("/scout_status", 20, velCallback);
    ros::Subscriber s2 = nh.subscribe("/odom", 20, odomCallback);

    ros::Rate r(10);
    while (ros::ok())
    {
        ros::spinOnce();
        
        ROS_INFO("disp_by_velocity : %.3f m\n"
         "disp_by_odom      : %.3f m",
         disp_by_velocity, disp_by_odom);
        r.sleep();
    }
    return 0;
}