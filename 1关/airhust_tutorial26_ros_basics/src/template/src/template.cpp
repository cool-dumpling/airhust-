#include <template.h>

#include <clocale>
#include <cstdlib>
#include <iostream>

using std::cout;
using std::endl;

// 全局变量定义
int mission_num = 0;
float if_debug = 0;
float err_max = 0.2;
void print_param()
{
  std::cout << "=== 控制参数 ===" << std::endl;
  std::cout << "err_max: " << err_max << std::endl;
  std::cout << "ALTITUDE: " << ALTITUDE << std::endl;
  std::cout << "if_debug: " << if_debug << std::endl;
  if(if_debug == 1) cout << "自动offboard" << std::endl;
  else cout << "遥控器offboard" << std::endl;
}


int main(int argc, char **argv)
{
  // 防止中文输出乱码
  setlocale(LC_ALL, "");
	//查询一下本机的语言系统，防止中文这种大字节出现乱码

  // 初始化ROS节点
  ros::init(argc, argv, "template");
	//产生一个节点，就是一个可执行文件
  ros::NodeHandle nh;
	//创建句柄，句柄的意思就是和ros通话的接口，就是在这下面发布通知和接受话题
	

  // 订阅mavros相关话题
  ros::Subscriber state_sub = nh.subscribe<mavros_msgs::State>("mavros/state", 10, state_cb);
	//订阅住无人机的状态，这个就是连接ros和飞控的句柄里面的subscribe
	//访问无人机飞控的连接状态，是否解锁
	//这个后面括号里面的东西就是在mavors里面的地址，把消息送到正确的位置，不同的命令需要传入不同的地址，查官方的文档
  ros::Subscriber local_pos_sub = nh.subscribe<nav_msgs::Odometry>("/mavros/local_position/odom", 10, local_pos_cb);
	//接收什么信息？接收的是无人机的位置信息，这个大括号里面是格式的意思，这个信息格式就是一个包含位置和方向的大整体
	//后面的三个是信息路径，最大信息数量，信息拿到后交给谁处理，交给回调函数

  // 发布无人机多维控制话题
  ros::Publisher mavros_setpoint_pos_pub = nh.advertise<mavros_msgs::PositionTarget>("/mavros/setpoint_raw/local", 100);
	//创建publisher这个话题，在nh.advertise()这个函数里面发布setpoint里面的消息，队列长度是100
	//为什么叫多维控制呢，因为mavros_msgs::PositionTarget这个消息类型不仅包含位置，还包含各种速度参数和倾斜角度参数

  // 创建服务客户端
	//分清一下话题和客户端，话题是单向的，发出去不会有回话，而客户端是双向的，同步，单次触发，但是是容易阻塞的
	//阻塞就是这一个客户端发布到服务端命令没结束之前程序是不会往下进行的
  ros::ServiceClient arming_client = nh.serviceClient<mavros_msgs::CommandBool>("mavros/cmd/arming");
	//这个就是创建一个客户端“client”，两个类型的变量
  ros::ServiceClient set_mode_client = nh.serviceClient<mavros_msgs::SetMode>("mavros/set_mode");

  // 设置话题发布频率，需要大于2Hz，飞控连接有500ms的心跳包
  ros::Rate rate(20);
	//如果500ms还没有收到消息，那无人机自己就死翘翘了

  // 参数读取

  nh.param<float>("err_max", err_max, 0);
  nh.param<float>("if_debug", if_debug, 0);
  print_param();
	//用到了yaml这个文件，在使用launch启动的时候，会把yaml加载到ros系统里面，然后这里就通过param这个函数读取一下这些参数

  
  int choice = 0;
  std::cout << "1 to go on , else to quit" << std::endl;
  std::cin >> choice;
	//scanf，printf换皮，为什么要都写成这样
	//我保留了一部分，才让你知到你学习的是cpp
  if (choice != 1) return 0;
  ros::spinOnce();
  rate.sleep();
  
  // 等待连接到飞控
  while (ros::ok() && !current_state.connected)
  {
    ros::spinOnce();//看一下是不是发来了消息，变量是不是更新了
    rate.sleep();//稍微休息一下
  }
  // 定义客户端变量，设置为offboard模式
  mavros_msgs::SetMode offb_set_mode;
	//创建一个变量
  offb_set_mode.request.custom_mode = "OFFBOARD";
	//小小赋值一下，此时还都是静态的

  // 定义客户端变量，请求无人机解锁
  mavros_msgs::CommandBool arm_cmd;
	//同理
  arm_cmd.request.value = true;

  // 记录当前时间，并赋值给变量last_request
  ros::Time last_request = ros::Time::now();

  while (ros::ok())
  {
    if (current_state.mode != "OFFBOARD" && (ros::Time::now() - last_request > ros::Duration(3.0)))
		//后面的东西是判断请求是否超时
    {
      if(if_debug == 1)
      {
        if (set_mode_client.call(offb_set_mode) && offb_set_mode.response.mode_sent)
        {
          ROS_INFO("Offboard enabled");
			//这些参数不都是我上面设置的吗，怎么会出问题呢（）
        }
      }
      else
      {
        ROS_INFO("Waiting for OFFBOARD mode");
      }
      last_request = ros::Time::now();
    }
    else
    {
      if (!current_state.armed && (ros::Time::now() - last_request > ros::Duration(3.0)))
      {
        if (arming_client.call(arm_cmd) && arm_cmd.response.success)
        {
          ROS_INFO("Vehicle armed");
        }
        last_request = ros::Time::now();
      }
    }
    // 当无人机到达起飞点高度后，悬停3秒后进入任务模式，提高视觉效果
    if (fabs(local_pos.pose.pose.position.z - ALTITUDE) < 0.2)
    {
      if (ros::Time::now() - last_request > ros::Duration(1.0))
      {
        mission_num = 1;
 	      last_request = ros::Time::now();
        break;
      }
    }

    mission_pos_cruise(0, 0, ALTITUDE, 0, err_max); 
	  //计算起飞点正上方高度和设定的高度是不是大于这个最大误差的函数，还有偏航角度
    mavros_setpoint_pos_pub.publish(setpoint_raw);
	  //开始了，发布了我的点组
    ros::spinOnce();
    rate.sleep();
  }
  

  while (ros::ok())
  {
    ROS_WARN("mission_num = %d", mission_num);
    
    switch (mission_num)
    {
      // mission1: 起飞
      case 1:
        if (mission_pos_cruise(0, 0, ALTITUDE, 0, err_max))
        {
          if(lib_time_record_func(1.0, ros::Time::now()))
			  //延时函数
          {
            mission_num = 2;
            last_request = ros::Time::now();
          } 
        }
	    else if(ros::Time::now() - last_request >= ros::Duration(3.0))
        {
          mission_num = 2;
          last_request = ros::Time::now();
          lib_time_init_flag = true;
        }
        break;

      //世界系前进
      case 2:
        if (mission_pos_cruise(4.0, 0.0, ALTITUDE, 1.57, err_max))
        {
          mission_num = 3;
          last_request = ros::Time::now();
        }
        break;
    
      //机体系右移
      case 3:
        if(current_position_cruise(0.0, -4.0, ALTITUDE, -1.57, err_max))
        {
          mission_num = 4;
          last_request = ros::Time::now();
        }
        break;

      //悬停
      case 4:
        if(hover(3.0))
        {
          mission_num = 5;
          last_request = ros::Time::now();
        }
        break;

      //降落
        case 5:
        if(precision_land())
        {
          mission_num = -1; // 任务结束
          last_request = ros::Time::now();
        }
        break;
    }
    mavros_setpoint_pos_pub.publish(setpoint_raw);
	  //不断地重复发，飞机这个健忘
    ros::spinOnce();
    rate.sleep();
    
    if(mission_num == -1) 
		//似道蒲
    {
      exit(0);
    }
  }
  return 0;
}


