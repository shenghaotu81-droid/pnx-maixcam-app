# pnx-maixcam-app

PNX 校内赛 MaixCAM 板端 App 工程。

- 源码来自 pnx-intramural-robot（`$PNX_VISION_DIR`），这里只负责打包，不改仓库代码。
- 配置每次从主仓库拷进 `config/`。
- 依赖（PnP、AprilTag、OpenCV 头文件）按主仓库 `vision/docs/maixcam-app-first-build.md` 第 2 节准备，放进 `deps/`。

## 仓库结构说明

pnx-maixcam-app/
├── CMakeLists.txt
├── main/CMakeLists.txt
├── app.yaml
├── .gitignore
├── deps/        本机准备的 OpenCV 和 AprilTag
├── config/      从比赛仓库复制的板端配置
├── build/       交叉编译产物
└── dist/        App 安装包
