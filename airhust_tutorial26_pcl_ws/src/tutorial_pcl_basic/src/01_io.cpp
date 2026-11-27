#include <pcl/common/common.h>
#include <pcl/io/pcd_io.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

#include <iostream>
#include <string>

#include "pcl_basic/path.hpp"

int main(int argc, char** argv) {
  const std::string path = (argc > 1) ? argv[1] : dataPath("demo_room.pcd");

  // 读文件。pcl::io::loadPCDFile 返回负数就是没读成功，S
  // 最常见的原因是路径不对，或者 pcd 里存的点类型不是 PointXYZI。
  pcl::PointCloud<pcl::PointXYZI>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZI>);
  if (pcl::io::loadPCDFile<pcl::PointXYZI>(path, *cloud) == -1) {
    std::cerr << "读不了 " << path << "，看看文件在不在\n";
    return 1;
  }

  // ---- TODO 1 -------------------------------------------------------------
  std::cout << "points   : " << cloud->size() << "\n"
            << "width    : " << cloud->width << "\n"
            << "height   : " << cloud->height << "\n"
            << "is_dense : " << cloud->is_dense << "\n";
  //这个主要就是cpp里面的打印函数，就是这样子写的
  //其中这个cloud是点云的结构体，然后各个参数就是它的成员，我们用 ->来进行访问
  // 打印点云的基本信息：点数、width、height、is_dense。
  //
  // 目标输出类似这样：
  //   点数     : 112400
  //   width    : 112400
  //   height   : 1
  //   is_dense : 1
  std::cout << "打印点云的基本信息：点数、width、height、is_dense\n";
  // -------------------------------------------------------------------------

  // ---- TODO 2 -------------------------------------------------------------
 pcl::PointXYZI min_pt, max_pt;
  //先设定两个变量min_pt,max_pt
  //注意这个变量的类型，是XYZI，那里面就是结构的四个，有这四个东西，可以通过结构来访问
  
  pcl::getMinMax3D(*cloud, min_pt, max_pt);
  //Parameters  
//[in]	cloud  	the point cloud data message   
//[out]  	min_pt	the resultant minimum bounds   
//[out]  	max_pt	the resultant maximum bounds 
//这个函数按照上面去看就很简单了，注意in和out 这个就是经过运算来算出cloud这个点云的界限
  std::cout << "bbox x [" << min_pt.x << ", " << max_pt.x << "]"
            << "  y [" << min_pt.y << ", " << max_pt.y << "]"
            << "  z [" << min_pt.z << ", " << max_pt.z << "]\n";
  // 求三个轴上的最小 / 最大坐标，打印包围盒。
  //
  // 目标输出类似这样：
  //   包围盒 x [-0.015, 8.015]  y [-0.015, 6.017]  z [-0.015, 2.611]
  std::cout << "打印包围盒：三个轴的最小值和最大值\n";
  // -------------------------------------------------------------------------

  // ---- TODO 3 -------------------------------------------------------------
   const pcl::PointXYZI& p0 = cloud->points[0];
  //&的作用就是“引用”，这句话的意思就是给这个cloud结构里面的第一个点取一个新的名字叫做p0
  //同样的，p0是一个结构，里面包含四个参数
  std::cout << "point0 (" << p0.x << ", " << p0.y << ", " << p0.z
            << ")  intensity " << p0.intensity << "\n";
  // 打印第 0 个点的 x、y、z、intensity。
  //
  // 目标输出类似这样：
  //   第 0 个点 (0.008, -0.004, 0.00006)  intensity 33.3
  std::cout << "打印第 0 个点的 x、y、z、intensity\n";
  // -------------------------------------------------------------------------

  // ---- TODO 4 -------------------------------------------------------------
  std::filesystem::create_directories("out");
  //这个的意思就是在cpp自带的库里面有一个函数create_directories()函数可以创建一个叫做括号里名字的文件
  const std::string out_path = "out/01_copy.pcd";
  //这句话的意思就是创建一个string（字符串）类型的变量out_path 并且赋值给“一个文件路径，这个就是out下面一个子文件”
  if (pcl::io::savePCDFileBinary(out_path, *cloud) != 0) {
    //这个函数就是in out里面的一个用来把点云储存在路径里面的函数，里面会返回一个值0，如果没有存放成功就会返回一个-1，自然就用一个if函数来做一下可视化判断
    std::cerr << "save failed: " << out_path << "\n";
    return 1;
  }
  std::cout << "saved to " << out_path << "\n";
  // 把点云原样存成 out/01_copy.pcd，二进制格式。
  //
  // 目标输出类似这样：
  //   存到 /.../out/01_copy.pcd
  std::cout << "把点云存成 out/01_copy.pcd\n";
  // -------------------------------------------------------------------------

  return 0;
}
