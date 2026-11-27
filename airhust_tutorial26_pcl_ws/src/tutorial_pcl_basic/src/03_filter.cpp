#include <pcl/filters/crop_box.h>
#include <pcl/filters/passthrough.h>
#include <pcl/filters/statistical_outlier_removal.h>
#include <pcl/filters/voxel_grid.h>
#include <pcl/io/pcd_io.h>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "pcl_basic/path.hpp"

using Cloud = pcl::PointCloud<pcl::PointXYZI>;

// 文件输入；连续处理时，这一步换成接收新一帧。
void readCloud(const std::string& path, Cloud& output) {
  if (pcl::io::loadPCDFile(path, output) < 0)
    throw std::runtime_error("读取失败: " + path);
  auto& points = output.points;
  points.erase(std::remove_if(points.begin(), points.end(), [](const auto& point) {
    return !std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(point.z);
  }), points.end());
  output.width = static_cast<std::uint32_t>(points.size());
  output.height = 1;
  output.is_dense = true;
  if (output.empty()) throw std::runtime_error("点云没有有限坐标");
}

void saveCloud(const Cloud& cloud, const std::string& file) {
  if (cloud.empty()) throw std::runtime_error("没有点可保存: " + file);
  if (pcl::io::savePCDFileBinary(outPath(file), cloud) < 0)
    throw std::runtime_error("保存失败: " + file);
  std::cout << "存到 " << outPath(file) << "\n";
}

// 输入只读，结果写入调用方提供的 output。
void downsample(const Cloud::ConstPtr& cloud, Cloud& output, float leaf) {
	
  pcl::VoxelGrid<pcl::PointXYZI> grid;//创建了一个grid变量来储存这个
	//voxelgrid这个下面有几个函数，就是下面的那些
  grid.setInputCloud(cloud);          // 输入一个点云
  grid.setLeafSize(leaf, leaf, leaf); // 设置像素块的大小
  grid.filter(output);                // 处理这个点云，把最后的结果保存到output里面


  // TODO 1：用 VoxelGrid 降采样，结果写入 output。
  // 参数见 3.3「怎么解决」，可以自行调整。
  // 示例（leaf = 0.05）：体素降采样后 91064 点。
  std::cout << "按体素大小合并重复点\n";
  // 棍母
}

void denoise(const Cloud::ConstPtr& cloud, Cloud& output, int mean_k, double stddev) {
	
  pcl::StatisticalOutlierRemoval<pcl::PointXYZI> sor;
	//除去冗杂的函数，同样包含下面这些子内容
  sor.setInputCloud(cloud);
  sor.setMeanK(mean_k);              // 这个函数就是它算几个邻居
  sor.setStddevMulThresh(stddev);    // 宽几个标准差，标准差越小，删掉越狠
  sor.filter(output);				//就是处理一下，输出


  // TODO 2：用 StatisticalOutlierRemoval 去噪，结果写入 output。
  // 参数见 3.3「怎么解决」，可以自行调整。
  // 示例（mean_k = 20，stddev = 1.0）：统计离群点去除后 90311 点。
  std::cout << "按邻居距离去除离群点\n";
  //gunmu feihua
}

void region(const Cloud::ConstPtr& cloud, Cloud& output) {
	
  pcl::CropBox<pcl::PointXYZI> crop;
	//这个同理，就是设置一个盒子的大小bro
  crop.setInputCloud(cloud);
  crop.setMin(Eigen::Vector4f(1.8f,  1.8f, 0.60f, 1.0f));
	//这个东西就是传入了一个打包的函数，就是x，y，z，占位，设置最小点和最大点
  crop.setMax(Eigen::Vector4f(3.5f,  4.5f, 1.20f, 1.0f));
  crop.filter(output);


  // TODO 3：用 CropBox，或依次在 x、y、z 上做 PassThrough，结果写入 output。
  // 范围见 3.3「怎么解决」，可以自行调整。
  // 示例（x 1.8~3.5、y 1.8~4.5、z 0.60~1.20）：区域内 3987 点。
  std::cout << "按给定范围提取区域\n";
  //weishenmeyaojiazheyihang kenghaiwo
	//我的意思是为什么这有个占位的赋值（）
}

int main(int argc, char** argv) try {
  // 先创建输入和中间结果容器，处理函数内部不创建点云。
  auto raw = pcl::make_shared<Cloud>();
  auto sampled = pcl::make_shared<Cloud>();
  auto denoised = pcl::make_shared<Cloud>();
  auto objects = pcl::make_shared<Cloud>();
	//这四个的意思创建几个储存点云的output，注意看后面的函数

  // 读取一帧。
  readCloud(argc > 1 ? argv[1] : dataPath("demo_room_noisy.pcd"), *raw);
  std::cout << "原始点数        : " << raw->size() << "\n";
  // 体素降采样。
  downsample(raw, *sampled, 0.05f);
  std::cout << "体素降采样后    : " << sampled->size() << "\n";
  // 统计去噪。
  denoise(sampled, *denoised, 20, 1.0);
  std::cout << "统计离群点去除后: " << denoised->size() << "\n";
  // 保存去噪后的点云，方便对比。
  saveCloud(*denoised, "03_denoised.pcd");
  // 提取区域。
  region(denoised, *objects);
  std::cout << "区域内点数      : " << objects->size() << "\n";
  // 保存区域内的点。
  saveCloud(*objects, "03_region.pcd");
  return 0;
} catch (const std::exception& e) {
  std::cerr << e.what() << "\n";
  return 1;
}
