# pnx-maixcam-app

PNX 校内赛 MaixCAM 板端 App 工程。正式应用 **PNX 视觉**（`pnx_vision`）当前版本为 1.0.10。

- [主组件](main/CMakeLists.txt)通过 `PNX_VISION_DIR` 编译比赛仓的 `vision/app/main.cpp` 和各库。1.0.10 的开局锚定后摆扫和 TAG 旋转搜索共用 ±0.50 rad 角度界。 [正式入口](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/README.md#正式主程序)
- [app.yaml](app.yaml) 是打包清单，升级时在这里递增版本。[config/app.yaml](config/app.yaml) 是主程序运行参数，[config/actions.yaml](config/actions.yaml) 是动作参数。正式程序按阶段选一路检测。
- OpenCV 4.10.0 RVV 组件随仓保存，打包时自动解包。按[首装指南](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/docs/maixcam-app-first-build.md)准备 SDK 和 `deps/` 下的 AprilTag。后续按[升级步骤](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/docs/maixcam-app-update.md)更新。

```bash
export MAIXCDK_PATH="$HOME/projects/MaixCDK"
export PNX_VISION_DIR="$HOME/projects/pnx-intramural-robot/vision"
maixcdk release -p maixcam --toolchain-id default
```

正式安装包为 `dist/pnx_vision_v1.0.10.zip`，1.0.9 及更早的安装包留作回退。板端从 `/root/config` 读取配置。合入 [gyro.yaml](config/gyro.yaml)，按安装方向核对轴和符号。已有配置缺少 `scale` 时按 1.0 读取，标定后修改板上 `/root/config/gyro.yaml` 并重启。启动时保持静止直至校准结束，再进入 Auto。初始化失败会在 `/root/app.log` 记录原因，自动流程使用电控角速度和命令回退。 [角速度比例修正与打包报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/gyro/docs/gyro-scale-report.md)

**上板前先核对[联调条件](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/docs/maixcam-app-next-steps.md)。** 电控需确认投放防重。按实物核对 [pose.yaml](config/pose.yaml) 中的出口 TAG。按实车核对 [adapter.yaml](config/adapter.yaml) 的 TAG 接近点和 RFID 停车中心。

### 1.0.10 摆扫配置

从 1.0.9 升级时，将 [config/app.yaml](config/app.yaml) 的 `search_left_heading_rad: -0.5` 合入板上 `/root/config/app.yaml` 后重启。右界为 `0.5`。TAG 右移超时进入全区仍先左转。 [实施报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-scan-bounds-report.md)

### 进场、MARK 重找和 RFID

将 1.0.9 的 [app.yaml](config/app.yaml)、[adapter.yaml](config/adapter.yaml)、[controller.yaml](config/controller.yaml)、[actions.yaml](config/actions.yaml) 合入板上 `/root/config` 后重启。进场 0.30 m/s 保角直行 1.50 s。跟随丢 MARK 后向丢失侧扫 1.0 rad，回正后以 0.30 m/s 横扫 1.42 m 再折返。找不到就以 0.40 m/s 向右找 TAG，速度在 actions.yaml 单独配置。右移超时后先左转扫全区。

MARK 目标仍为 `[0.27, 0.05]` m，横向投放容差 0.04 m，表观速度要求小于 0.25 m/s，连续 3 帧。航向增益 0.65。退出对准 RFID `[1.27, 0.09]` m，停 0.5 s 后交替前后、左右重试，每轴默认 ±0.15 m。 [赛前实施报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-match-report.md)

### Auto 逐轮日志

**调试基线。** 将 [config/app.yaml](config/app.yaml) 的 `log_enabled: 1` 和 `deliver_relative_speed_max_mps: 0.25` 同步到板上 `/root/config/app.yaml` 后重启。安装 ZIP 后仍须核对板上配置。投放要求表观速度模长严格小于 0.25 m/s，连续确认仍为 3 帧。

每轮 Auto 在 `/root/logs/` 新建一份 CSV，文件头记录启动配置。写入失败查看 `/root/app.log`。缺少开关或设为 0 时关闭，比赛建议日志保持为 1、显示设为 0，重启生效。 [日志导出](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/README.md#auto-逐轮日志) · [实施报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-auto-log-report.md)

### 正式程序跟随与摆扫配置

**1.0.6 以 `43c962e` 为实车基线。** 升级前备份板上的 `/root/config`，按[配置迁移清单](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-search-recovery-report.md#板端配置迁移)合并以下三份配置后重启。回退到 1.0.5 时同时还原备份。

- [adapter.yaml](config/adapter.yaml) 的 `scan_angular_velocity` 从 0 恢复为 0.2 rad/s，只用于未锚定开局。首段 2.5 s，之后每 5 s 换向。
- [actions.yaml](config/actions.yaml) 删除两项旋转界，保留横移速度 −0.3 m/s 和航向死区 0.15 rad。
- [app.yaml](config/app.yaml) 删除旧的旋转超时和第三层配置。重找以 0.2 rad/s 先扫丢失侧，8 s 后扩到 [−0.3, 0.5] rad。无侧别或横移超时直接扫全区，默认先右转。新增 `approach_lookahead_s: 0.2`，设为 0 只看当前距离。方位前瞻仍由 `bearing_lookahead_s` 控制。

以下记录旧版本的配置变化。

1.0.5 保留实车配置，将 [config/app.yaml](config/app.yaml) 中的 `bearing_lookahead_s: 0.2` 补入板上 `/root/config/app.yaml` 后重启。缺项取 0.2 s，设为 0 按一帧预测，任一方位界设为 0 才关闭方位限制。MARK 和 TAG 在跟随、旋转重找时共用 0.22 m 近距线。预留退速受两轴上限约束，方位缩放到零时仍可退让。[方位前瞻与打包报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-bearing-lookahead-report.md)

1.0.4 在板端基线 `d6da9c6` 上只为 [config/app.yaml](config/app.yaml) 新增 `approach_recovery_gain: 1.5`。合入板上 `/root/config/app.yaml` 后重启，缺项同样取 1.5。跟随和重找 MARK 时，定位距离小于 0.22 m 就沿法向退让。增益设为 0 时只禁止继续靠近。其余阶段及投放条件不变。[退让与打包报告](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-approach-recovery-report.md)

从早期版本升级时，将 [config/app.yaml](config/app.yaml) 的新增键合入板端 `/root/config/app.yaml`，删掉 `full_circle_scan_angular_velocity_radps` 和 `omega_limit_bearing_rad`。旧版板端第三层摆扫为 ±1.5 rad、1.0 rad/s，Follow 左右方位幅度为 0.25、0.42 rad。板上已调的控制器、标定与目标位置沿用原值。构建时使用含跟随与摆扫修改的比赛仓源码。[实施与验证](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/app/docs/main-follow-implementation-report.md)

## 跟随工具与旧版配置

[跟随工具](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/app/tools/app-test/README.md#构建)在比赛仓独立打包，复用本仓依赖，保留原应用 ID。它从板上读取自己的检测开关，`mark_enabled` 和 `tag_enabled` 各用 1 开启、0 关闭。两应用可共存，共用各库配置，切换前先退出正在运行的应用。以下版本号为跟随工具版本。

- 升级到 0.1.12 时，按 [controller.yaml](config/controller.yaml) 更新板上的 `/root/config/controller.yaml`。在 `position` 下将原 `feedforward_gain` 的值分别填入 `feedforward_gain_x`（纵向）和 `feedforward_gain_y`（横向），删掉旧键。每轴取 1.0 保留全量前馈，取 0.0 关闭该轴前馈。若还在使用 `position.gain`，将原值分别填入 `gain_x` 和 `gain_y`，删掉旧键。保留原航向和滤波参数，修改后重启。
- 0.1.13 沿用 0.1.12 的板端配置。每次启动在原日志中追加一行 `START`，每帧追加一行 `DATA`，记录交给发送线程的指令和本轮反馈。缺反馈写 `nan,nan,nan`。[日志格式与验证](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/a24b4b1ffeaccd83f9bcf393c96b571de583f2fc/vision/app/docs/follow-log-report.md)
- 0.1.14 在 `START` 末尾追加航向增益 `heading_gain` 和航向滤波系数 `yaw_alpha`，沿用板上现有配置和 `DATA` 格式。

## 依赖与回退

`cmake/opencv/` 中的 OpenCV 归档和许可证、`config/` 中的配置随 Git 保存。生成的头文件和库放在被忽略的 `build/`，本机 `deps/` 和安装包 `dist/` 也沿用现有忽略规则。保留打包目录里上一版的 ZIP 以便直接回退。

跟随工具原 0.1.0 至 0.1.14 的 ZIP、发布记录和解包目录已移到比赛仓工具目录的 `dist/archive/`。外层 `dist/` 另有独立打包的 0.1.14。跟随工具从 v0.1.6 退回 OpenCV 4.9 时，使用归档的 v0.1.5 ZIP。若需重新构建，在独立工作树使用旧部署提交 `206f1b2`、对应视觉源码和原来的 4.9 依赖。[安装及重建回退步骤](https://github.com/shenghaotu81-droid/pnx-intramural-robot/blob/main/vision/docs/maixcam-app-update.md#4-回退)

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
