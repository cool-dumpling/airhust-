# airhust-
你好这是我的填空题
1.**第一关**网络配置问题，在虚拟机网络设置上面检查自己电脑的端口以及dns的混合端口，把网络设置改正，以打开浏览器作为参照

https://github.com/HarryGit-HUST/airhust_tutorial2026_ws这个是5关文件

<img width="846" height="396" alt="图片1" src="https://github.com/user-attachments/assets/8ad08603-940b-4013-a5df-5336f23ac926" />

从头开始配置，先是下载iso文件，然后打开虚拟机，新建，巴拉巴拉配置，就是讲义第一节

最容易碰到的问题就是连不上网的问题，是你的虚拟机设置有问题，注意看第一条

编译未通过原因

git clone https://github.com/HarryGit-HUST/airhust_tutorial2026_ws.git

先是加载好git之后克隆这个仓库，编译

然后发现第一个编译失败

<img width="783" height="123" alt="图片2" src="https://github.com/user-attachments/assets/f47abaaf-2ab2-42db-85ab-815cf3425975" />

这个就是在第一关源码里面找到package（找到那个大代码，进去找到第一关，再点一下，src，drone_bringup,之后找到cmake list 和package）

然后把这个<depend>geometry_msgs</depend>路径加到package前面

下面那个报错也是同理，就是在xml这个文件里面没有包含相应的依赖

<img width="1817" height="412" alt="图片3" src="https://github.com/user-attachments/assets/4a05b93b-fb9c-45e1-805a-a3317834ac85" />


两个依赖装好之后，发现引用的头文件找不到

在Cmakelist里面找到find package和catkin package里面把drone_backend补进去就ok

<img width="1430" height="63" alt="图片4" src="https://github.com/user-attachments/assets/4f0a1eee-40a9-47bb-a929-e84bb74cc24e" />


进入第一关里面的题目，打开源码里面的flight node，发现TODO

<img width="1523" height="190" alt="图片5" src="https://github.com/user-attachments/assets/32951c8c-85d8-4b68-b3b8-ac4d9c0bd2ad" />


找到学长原来的石山代码，发现心跳包，一一对照

第二个TODO接受障碍物距离，根据题目说的节点把接受目标改正一下

<img width="658" height="91" alt="图片6" src="https://github.com/user-attachments/assets/6be33c02-9967-4e01-8c87-80c168c9bd0c" />


注意加上这两个，编译一下flight mode

/drone/sensor/obstacle_distance看一下就知道是传给传感器

第三个就是设置高度

第四个就是说距离障碍物的距离，根据题干就好

第五个在这个时间里面我们要注意，这个时间必须是now，而不是没有now，这样的时间设置是没有意义的

第六个就是把setpoint改进去，你发现上面哪些变量都是setpoint开头的

第一关难的就是构建虚拟机，可以参照第一个虚拟机的一步一步做

滚木飞机在自己虚拟起飞了

<img width="862" height="937" alt="图片7" src="https://github.com/user-attachments/assets/bdd6b9e3-e3a2-4853-bbf5-d5f6b5e079f9" />

2**第二关**
roslaunch px4 mavros_posix_sitl.launch

启动仿真
cd ~/airhust_tutorial2026_ws/1关/airhust_tutorial26_ros_basics

进入工作空间

ls src/template 找到解压好的template

catkin_make 编译

source devel/setup.zsh 加载工作区环境

rosparam load src/template/config/template.yaml配置文件做参考

rosrun template template； run template里面的同名程序

看下面的程序解释，这个函数是在template.h里面

接下来就是看这一篇蜜汁解释，有点死了

第三关，四关打算看点云方向
