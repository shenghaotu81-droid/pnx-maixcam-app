# pnx-maixcam-app

PNX 校内赛 MaixCAM 板端 App 工程。正式应用 **PNX 视觉**（`pnx_vision`）从 0.1.0 起独立发布。

- [主组件](main/CMakeLists.txt)通过 `PNX_VISION_DIR` 编译比赛仓的 `vision/app/main.cpp` 和各库。首版对应[正式主程序](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/app/README.md#正式主程序)，需要带动作库和串口取消接口的视觉源码。
- [app.yaml](app.yaml) 是打包清单，升级时在这里递增版本。[config/app.yaml](config/app.yaml) 是主程序运行参数，[config/actions.yaml](config/actions.yaml) 是动作参数。正式程序按阶段选一路检测。
- OpenCV 4.10.0 RVV 组件随仓保存，打包时自动解包。按[首装指南](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/docs/maixcam-app-first-build.md)准备 SDK 和 `deps/` 下的 AprilTag。后续按[升级步骤](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/docs/maixcam-app-update.md)更新。

```bash
export MAIXCDK_PATH="$HOME/projects/MaixCDK"
export PNX_VISION_DIR="$HOME/projects/pnx-intramural-robot/vision"
maixcdk release -p maixcam --toolchain-id default
```

首版安装包为 `dist/pnx_vision_v0.1.0.zip`。安装包带 `config/`，程序从 **`/root/config`** 读取。首次使用补齐缺少的文件，保留实车标定、阈值和控制器增益。启动失败时查看 `/root/app.log`。[测试与打包报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/app/docs/main-test-report.md)

**上板前先核对[联调条件](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/335c9e7b029c6525840168ce746aaa3d431822af/vision/docs/maixcam-app-next-steps.md)。** 电控需确认投放防重。按实物核对 [pose.yaml](config/pose.yaml) 中的出口 TAG。当前 [adapter.yaml](config/adapter.yaml) 接近和后退距离均为 0.5 m，正对到位后可能没有退车速度，后退目标需实测设到结束 RFID 后方。

### 正式程序跟随与摆扫配置

将 [config/app.yaml](config/app.yaml) 的新增键合入板端 `/root/config/app.yaml`，删掉 `full_circle_scan_angular_velocity_radps` 和 `omega_limit_bearing_rad`。默认第三层摆扫为 ±1.57 rad、1.0 rad/s，Follow 左右方位幅度为 0.42、0.25 rad。板上已调的控制器、标定与目标位置沿用原值。构建时使用含跟随与摆扫修改的比赛仓源码。[实施与验证](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-follow-implementation-report.md)

## 跟随工具与旧版配置

[跟随工具](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/app/tools/app-test/README.md#构建)在比赛仓独立打包，复用本仓依赖，保留原应用 ID。它从板上读取自己的检测开关，`mark_enabled` 和 `tag_enabled` 各用 1 开启、0 关闭。两应用可共存，共用各库配置，切换前先退出正在运行的应用。以下版本号为跟随工具版本。

- 升级到 0.1.12 时，按 [controller.yaml](config/controller.yaml) 更新板上的 `/root/config/controller.yaml`。在 `position` 下将原 `feedforward_gain` 的值分别填入 `feedforward_gain_x`（纵向）和 `feedforward_gain_y`（横向），删掉旧键。每轴取 1.0 保留全量前馈，取 0.0 关闭该轴前馈。若还在使用 `position.gain`，将原值分别填入 `gain_x` 和 `gain_y`，删掉旧键。保留原航向和滤波参数，修改后重启。
- 0.1.13 沿用 0.1.12 的板端配置。每次启动在原日志中追加一行 `START`，每帧追加一行 `DATA`，记录交给发送线程的指令和本轮反馈。缺反馈写 `nan,nan,nan`。[日志格式与验证](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/app/docs/follow-log-report.md)
- 0.1.14 在 `START` 末尾追加航向增益 `heading_gain` 和航向滤波系数 `yaw_alpha`，沿用板上现有配置和 `DATA` 格式。

## 依赖与回退

`cmake/opencv/` 中的 OpenCV 归档和许可证、`config/` 中的配置随 Git 保存。生成的头文件和库放在被忽略的 `build/`，本机 `deps/` 和安装包 `dist/` 也沿用现有忽略规则。保留打包目录里上一版的 ZIP 以便直接回退。

跟随工具原 0.1.0 至 0.1.14 的 ZIP、发布记录和解包目录已移到比赛仓工具目录的 `dist/archive/`。外层 `dist/` 另有独立打包的 0.1.14。跟随工具从 v0.1.6 退回 OpenCV 4.9 时，使用归档的 v0.1.5 ZIP。若需重新构建，在独立工作树使用旧部署提交 `206f1b2`、对应视觉源码和原来的 4.9 依赖。[安装及重建回退步骤](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/docs/maixcam-app-update.md#4-回退)

## 仓库结构说明

```text
pnx-maixcam-app/
├── CMakeLists.txt
├── main/CMakeLists.txt
├── app.yaml
├── .gitignore
├── cmake/opencv/  App 私有的 OpenCV 组件、库和许可证
├── deps/          本机准备的 AprilTag
├── config/        随包安装的板端配置模板
├── build/         交叉编译产物
└── dist/          正式 App 安装包
```

OpenCV 的构建参数、板端耗时和逐帧对照见 [4.10 RVV 实施报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/docs/performance/implementation/maixcam-pro-opencv-rvv-deployment.md)。
