# Module07 Task 1 - DC Motor: GIGA R1 WiFi + Mega-F5

状态：仅完成资料审查及 GIGA 编译环境准备。电气兼容性未确认，禁止烧录及带电运行电机。
本项目不再采用 ESP32、L298N 或 TB6612 接线。原准备文件完整保存在 `backups/esp32-preparation/`；根目录旧 DRIVER_COMPARISON.md / EXPERIMENT_PLAN.md 为历史通用参考，不适用于当前装置。当前实验计划见 GIGA_MEGA_F5_AUDIT.md。

## 软件

- PlatformIO Core 6.2.0。
- 平台 ststm32@20.1.0，board=giga_r1_m7，Arduino 框架，M7 核。
- `pio run -e giga_review` 仅编译，不接触串口或下载程序。
- `src/main.cpp` 只准备 115200 串口状态输出，无 pinMode / digitalWrite / analogWrite。它不是已完成的电机控制程序，也不能使已供电的未知 Shield 安全。
- 当前没有指定 upload_port。COM3 曾是 ESP32 的 CP210x，不能沿用为 GIGA 端口。
- 不启动串口监视器、不进行 1200 bps touch、DFU 或复位。

## 硬件待确认

适配器输出电压/电流/极性、电机额定电压/电流、实际 M1-M6 通道、PCB 版本全部未知。当前对话可见照片是此前 Servo / Stepper，不包含可核验的 Mega-F5 正反面与电源标签；未依据不存在的清晰照片推断。

电气疑点见审查文档。不得将编译成功写成电气兼容、上传成功或电机运行成功。
Servo、Stepper 的已有文件及照片/日志不改动；Full-step 和 Half-step 的实际转角仍未测量。本轮未做堵转实验，未生成任何测量结果，未提交 GitHub。

## 本轮检查结果

`pio run -e giga_review` 成功，RAM 45,384 B，Flash 94,952 B；框架 framework-arduino-mbed 4.6.0。记录见 records/build-review-2026-12-02.txt。
`pio device list --json-output` 本轮最终返回 []，未检测到串口，不能确认 GIGA COM 端口。
Servo 9个文件、Stepper 38个文件（均排除 .pio）内容/相对路径聚合 SHA256 与审查前一致，见 records/preservation-2026-12-02.txt。
