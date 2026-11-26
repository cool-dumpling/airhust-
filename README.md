# airhust-
你好这是我的填空题
1.网络配置问题，在虚拟机网络设置上面检查自己电脑的端口以及dns的混合端口，把网络设置改正，以打开浏览器作为参照
2.https://github.com/HarryGit-HUST/airhust_tutorial2026_ws这个是5关文件
3.关卡目录
4.从头开始配置，先是下载iso文件，然后打开虚拟机，新建，巴拉巴拉配置，就是讲义第一节
5.最容易碰到的问题就是连不上网的问题，是你的虚拟机设置有问题，注意看第一条
6.编译未通过原因
git clone https://github.com/HarryGit-HUST/airhust_tutorial2026_ws.git
先是加载好git之后克隆这个仓库，编译
然后发现第一个编译失败

这个就是在第一关源码里面找到package（找到那个大代码，进去找到第一关，再点一下，src，drone_bringup,之后找到cmake list 和package）
然后把这个<depend>geometry_msgs</depend>路径加到package前面
下面那个报错也是同理，就是在xml这个文件里面没有包含相应的依赖
7.
8.两个依赖装好之后，发现引用的头文件找不到
9.在Cmakelist里面找到find package和catkin package里面把drone_backend补进去就ok
10.
11.进入第一关里面的题目，打开源码里面的flight node，发现TODO
12.找到学长原来的石山代码，发现心跳包，一一对照
13.第二个TODO接受障碍物距离，根据题目说的节点把接受目标改正一下
14.
15.注意加上这两个，编译一下flight mode

16./drone/sensor/obstacle_distance看一下就知道是传给传感器
17.第三个就是设置高度
18.第四个就是说距离障碍物的距离，根据题干就好
19.第五个在这个时间里面我们要注意，这个时间必须是now，而不是没有now，这样的时间设置是没有意义的
20.第六个就是把setpoint改进去，你发现上面哪些变量都是setpoint开头的
21.第一关难的就是构建虚拟机，可以参照第一个虚拟机的一步一步做
22.
23.滚木飞机在自己虚拟起飞了
24.第二关
25.roslaunch px4 mavros_posix_sitl.launch
26.启动仿真
27.cd ~/airhust_tutorial2026_ws/1关/airhust_tutorial26_ros_basics
28.进入工作空间
29.ls src/template 找到解压好的template
30.catkin_make 编译
31.source devel/setup.zsh 加载工作区环境
32.rosparam load src/template/config/template.yaml配置文件做参考
33.rosrun template template； run template里面的同名程序
34.看下面的程序解释，这个函数是在template.h里面
35.接下来就是看这一篇蜜汁解释，有点死了
36.第三关，四关打算看点云方向，机器人视觉，点云是雷达，视觉是摄像机，就是学习部分了
