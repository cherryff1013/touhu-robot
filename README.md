# Touhu Robot

基于 STM32MP257、STM32G474 和 Qt/QML 的智能投壶机器人代码仓库。项目包含上位交互界面、投掷机构控制、底盘九宫格移动、命中检测与比赛/展示流程控制，面向“智承古礼”的投壶互动场景。

## 项目结构

```text
.
├── Control_M33_STM32MP257/   # STM32MP257 Cortex-M33 控制端
├── GUI_qt_A35_STM32MP257/    # STM32MP257 Cortex-A35 Qt/QML 图形界面
└── Touhu_Car_STM32G474/      # STM32G474 九宫格移动底盘
```

## 功能概览

### A35 Qt/QML 交互界面

`GUI_qt_A35_STM32MP257` 是运行在 STM32MP257 Cortex-A35 Linux 侧的触控界面工程，使用 Qt Quick/QML 实现。

- 首页模式选择：展示模式、对战模式。
- 难度与角色选择：支持郭舍人、林冲、司马光等投壶角色展示。
- 展示模式：显示机器人命中次数，支持按住说话的语音交互入口。
- 对战模式：分别统计机器人和挑战者命中次数。
- 通过 `ttyReader` 监听 M33/机器人侧消息，例如 `ADD_ROBOT`、`ADD_PEOPLE`，实时更新命中计数。
- 资源文件通过 `qml.qrc` 管理，包含 QML 页面、按钮组件、计分板和背景图片。

构建入口：

- `GUI_qt_A35_STM32MP257/GUI_touhu_qt.pro`
- `GUI_qt_A35_STM32MP257/main.cpp`
- `GUI_qt_A35_STM32MP257/main.qml`

### MP257 M33 投壶控制端

`Control_M33_STM32MP257` 是 STM32MP257 Cortex-M33 侧固件，负责连接 A35 Linux 界面、投掷机构、舵机和传感器。

- 使用 OpenAMP/RPMsg 虚拟串口与 A35 侧通信。
- 解析来自上层的文本命令，命令以换行结束，支持 `COMMAND` 或 `COMMAND=ARG` 格式。
- 控制取箭、夹箭、滑箭、投壶、舵机角度、底盘回中、自动投壶和对战流程。
- 根据视觉/测距输入 `HU_POS=CX:x,CY:y,DIST:d` 估算投掷电机速度。
- 维护自动模式、对战模式、视频触发模式等状态机。
- 初始化 IMU 姿态解算、PWM、UART、定时器和 OpenAMP 通道。

主要命令包括：

| 命令 | 功能 |
| --- | --- |
| `TAKE_ARROW=pos` | 移动到取箭位置并张开夹爪 |
| `CLIP_ARROW` | 夹紧箭 |
| `SLIP_ARROW` | 设置滑箭舵机状态 |
| `TOUHU=pos` | 设置投掷终点并准备释放 |
| `RELEASE_ANGLE=angle` | 设置释放角度 |
| `SPEED=value` | 设置投掷电机最大速度 |
| `HU_POS=CX:x,CY:y,DIST:d` | 输入壶的位置和距离，自动计算速度 |
| `MOVE` | 触发一次移动/投掷相关动作 |
| `AUTO_MOVE` / `AUTO_STOP` | 自动投壶移动/静止流程 |
| `PK_MOVE` / `PK_STOP` | 对战模式移动/静止流程 |
| `ADD_PEOPLE` | 记录人工方命中/切换机器人动作 |
| `video_only_touhu` | 视频触发单次投壶 |
| `video_auto_touhu` | 视频触发自动投壶 |
| `video_take_arrow` | 视频触发取箭 |
| `ADD_DISTANCE=value` | 调整测距补偿 |

核心入口：

- `Control_M33_STM32MP257/CM33/NonSecure/Core/Src/main.c`
- `Control_M33_STM32MP257/CM33/NonSecure/OPENAMP/`
- `Control_M33_STM32MP257/STM32CubeIDE/CM33/NonSecure/`

### G474 九宫格底盘

`Touhu_Car_STM32G474` 是 STM32G474 侧底盘控制工程，负责九宫格移动定位和本地调试显示。

- 四路编码器采集底盘轮速/里程。
- TIM8 PWM 驱动四路电机。
- PID 闭环控制底盘移动。
- `nine_grid.c` 按预设坐标点循环移动，实现九宫格投壶位置切换。
- USART1 接收移动指令，触发 `nine_grid_move_next()`。
- SSD1306 OLED 菜单显示状态、变量和调试信息。
- 支持按键输入、HX711 重量检测和命中计数逻辑，命中时可通过串口发送 `HIT`。

核心入口：

- `Touhu_Car_STM32G474/car_stm32g474.ioc`
- `Touhu_Car_STM32G474/Core/Src/main.c`
- `Touhu_Car_STM32G474/code/nine_grid.c`
- `Touhu_Car_STM32G474/code/motor.c`
- `Touhu_Car_STM32G474/code/pid.c`
- `Touhu_Car_STM32G474/code/encoder.c`
- `Touhu_Car_STM32G474/code/arrow_counter.c`

## 通信关系

```text
A35 Linux Qt/QML
    │
    │ OpenAMP / RPMsg 虚拟串口
    ▼
MP257 Cortex-M33 控制固件
    │
    ├── PWM / UART / GPIO / IMU / 传感器
    │
    └── 投壶机构、取箭机构、舵机、运动状态机

STM32G474 底盘
    ├── USART1 接收移动命令
    ├── 编码器 + PID + PWM 控制四轮移动
    └── OLED / 按键 / HX711 命中检测
```

## 开发环境

- STM32CubeIDE：用于 MP257 M33 工程。
- STM32CubeMX / STM32CubeIDE / Keil MDK-ARM：用于 G474 工程。
- Qt 5/Qt 6 + Qt Quick + Qt Virtual Keyboard：用于 A35 图形界面。
- 目标硬件：STM32MP257 平台、STM32G474 底盘控制板及投壶机构外设。

## 使用说明

1. 在 STM32CubeIDE 中打开 `Control_M33_STM32MP257/STM32CubeIDE/CM33/NonSecure`，编译并下载 M33 固件。
2. 在 Qt Creator 中打开 `GUI_qt_A35_STM32MP257/GUI_touhu_qt.pro`，部署到 STM32MP257 A35 Linux 侧。
3. 使用 STM32CubeMX/Keil 打开 `Touhu_Car_STM32G474/car_stm32g474.ioc` 或 `Touhu_Car_STM32G474/MDK-ARM/car_stm32g474.uvprojx`，编译并下载 G474 底盘固件。
4. 确认 A35 与 M33 的 RPMsg/TTY 通道正常，M33 与底盘/外设串口连接正确。
5. 启动界面后选择展示或对战模式，通过触控、语音或视觉侧命令触发投壶流程。

## 仓库说明

本仓库保留源码、工程配置和界面资源；忽略本地用户配置、编译输出、中间文件、日志和 IDE 缓存。若需要完整复现工程，请确保本机已安装对应的 STM32、Keil 和 Qt 工具链。
