# pnx-maixcam-app

PNX 校内赛 MaixCAM 板端 App 工程。

- 源码来自 pnx-intramural-robot（`$PNX_VISION_DIR`），本仓负责 MaixCAM App 的依赖和打包。
- [主组件](main/CMakeLists.txt)编译 `app/src` 和 `localization/src`，入口仍用 `app/tools/app-test`。[动作配置](config/actions.yaml)随包安装，当前跟随测试不加载它。
- `config/` 已包含配置模板，日常打包沿用已调好的配置。跟随测试从 [app-test.yaml](config/app-test.yaml) 读取检测开关，安装后将该文件同步到板上的 `/root/config`。`mark_enabled` 和 `tag_enabled` 各用 `1` 开启、`0` 关闭。 [应用配置](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/README.md#板端部署配置)
- OpenCV 4.10.0 RVV 跟随部署仓，打包时自动解包并随 App 安装。`deps/` 按 [首装指南](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/docs/maixcam-app-first-build.md) 准备 AprilTag。
- 更新后依然使用 `maixcdk release -p maixcam --toolchain-id default`。应用继续读取板上的 `/root/config`，已有标定和阈值可直接沿用。
- 升级到 0.1.12 时，按 [controller.yaml](config/controller.yaml) 更新板上的 `/root/config/controller.yaml`。在 `position` 下将原 `feedforward_gain` 的值分别填入 `feedforward_gain_x`（纵向）和 `feedforward_gain_y`（横向），删掉旧键。每轴取 1.0 保留全量前馈，取 0.0 关闭该轴前馈。若还在使用 `position.gain`，将原值分别填入 `gain_x` 和 `gain_y`，删掉旧键。保留原航向和滤波参数，修改后重启。
- 0.1.13 沿用 0.1.12 的板端配置。每次启动在原日志中追加一行 `START`，每帧追加一行 `DATA`，记录交给发送线程的指令和本轮反馈。缺反馈写 `nan,nan,nan`。[日志格式与验证](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/follow-log-report.md)
- 0.1.14 在 `START` 末尾追加航向增益 `heading_gain` 和航向滤波系数 `yaw_alpha`，沿用板上现有配置和 `DATA` 格式。

## 依赖与回退

`cmake/opencv/` 中的 OpenCV 归档和许可证、`config/` 中的配置随 Git 保存。生成的头文件和库放在被忽略的 `build/`，本机 `deps/` 和安装包 `dist/` 也沿用现有忽略规则。保留打包目录里上一版的 ZIP 以便直接回退。

从 v0.1.6 退回 OpenCV 4.9 时，重新安装 `dist/<App ID>_v0.1.5.zip`（App ID 以 `app.yaml` 为准），继续使用板上的 `/root/config`。需要重新打包时，在独立工作树使用旧部署提交 `206f1b2` 和原来的 4.9 依赖。 [安装及重建回退步骤](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/fix/vision-performance/vision/docs/maixcam-app-update.md#4-回退)

## 仓库结构说明

pnx-maixcam-app/
├── CMakeLists.txt
├── main/CMakeLists.txt
├── app.yaml
├── .gitignore
├── cmake/opencv/  App 私有的 OpenCV 组件、库和许可证
├── deps/          本机准备的 AprilTag
├── config/      从比赛仓库复制的板端配置
├── build/       交叉编译产物
└── dist/        App 安装包

OpenCV 的构建参数、板端耗时和逐帧对照见 [4.10 RVV 实施报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/fix/vision-performance/vision/docs/performance/implementation/maixcam-pro-opencv-rvv-deployment.md)。
