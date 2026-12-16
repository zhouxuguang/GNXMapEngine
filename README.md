# GNXMapEngine

GNXMapEngine 是一个基于 [GNXEngine](https://github.com/zhouxuguang/GNXEngine) 的 C++ 三维地球渲染项目，可从太空全景一路缩放到区域地形。引擎以 WGS 84 椭球为基准，通过四叉树按视距细化瓦片，异步加载影像与 DEM 高程，并通过视锥和地平线剔除跳过不可见的瓦片。相机面板可查看目标经纬度和相机距离，也可切换地球光照与大气渲染算法。

## 效果图

![从太空俯瞰以非洲、欧洲和中东为中心的地球](screenshots/showcase/globe.jpg)

| 东亚海岸与岛链 | 喜马拉雅山脉与地平线大气 |
| --- | --- |
| ![从西太平洋望向东亚海岸、朝鲜半岛和日本列岛](screenshots/showcase/east-asia.jpg) | ![斜视下的喜马拉雅山脉、青藏高原与蓝色大气边缘](screenshots/showcase/himalayas.jpg) |

演示底图使用了仓库中的 [Natural Earth 影像](GNXMapEngine/asset/NaturalEarth/NE2_50M_SR_W.jpg)。

## 交互演示

从地球全景缩放到喜马拉雅地区，然后依次平移、旋转和倾斜视角。

![滚轮缩放、左键拖动平移、右键横拖旋转、中键拖动倾斜的循环演示](screenshots/showcase/interaction.gif)

[查看或下载 MP4 原视频](screenshots/showcase/interaction.mp4)

| 鼠标操作 | 相机响应 |
| --- | --- |
| 滚动滚轮 | 缩放 |
| 按住左键拖动 | 平移地图 |
| 按住右键横向或纵向拖动 | 横向改变方位角，纵向缩放 |
| 按住中键纵向拖动 | 改变俯仰角 |

## 开发文档

- [地平线剔除](GNXMapEngine/doc/HorizonCulling.md)
- [滚轮缩放回归记录](screenshots/scroll_zoom/README.md)
