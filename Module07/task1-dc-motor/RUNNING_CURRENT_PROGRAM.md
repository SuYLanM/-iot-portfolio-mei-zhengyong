# 独立 Running Current 测量程序

## 最新状态：已烧录，等待SET/START（2026-12-02）

用户确认外部电机电源关闭、USB连接、UNI-T UT131C的COM/10A插孔和直流10A档、保险丝完好及电机单线串联后，已关闭旧COM13监视器并成功烧录 `giga_running_current`。程序启动后仍为COM13（2341:0266，同一序列号）。

115200串口实际收到 `Stop: M1 D16=LOW D17=LOW; PWM=0%; Await SET and START; no automatic motor operation`。新终端标题为 **Running Current - COM13 - Await SET START**，连接保持打开。助手未发送SET、START、STOP或其他控制指令，未启动电机或测量电流。

上传日志：`records/upload-running-current.txt`；准备状态：`records/running-current-await-set-start.txt`；实时日志：`logs/device-monitor-261202-142806.log`。仪表连接和保险丝完好由用户现场确认，不是助手远程实测结果；电机/电源额定参数未补造。原自动程序、原实验记录和Servo/Stepper保持不变。

以下保留准备阶段的设计与编译记录；其中“未烧录/本轮”描述对应此前准备阶段。

原自动测试源码 `src/main.cpp`、原START日志与实验数据保持不变。新源码为 `src/running_current/main.cpp`，环境 `giga_running_current`。默认环境仍为原 `giga_dc_motor`；两个环境通过build_src_filter分别选取一个入口，不同时链接。

## 控制方式

- 仍使用GIGA M7、Mega-F5 M1、D16/D17。复用原程序的双桥臂控制方式和Mbed Ticker软件PWM方法，目标500Hz。没有改接GPIO，也没有直接对D16/D17使用analogWrite。
- setup将D16/D17置LOW，等待串口；程序启动前的引导阶段状态未重新验证。
- `SET FWD 25`：仅选择正转25%，不动作。
- `SET REV 50`：仅选择反转50%，不动作。可选25、50、75、100%，大小写敏感。
- `START`加换行：只运行已选方向和一档占空比，固定上限3000ms，然后请求双LOW停止。不切换方向、不自动换档、不重复。
- `STOP`加换行：收到完整命令后中止；也支持单字符`!`，无需换行。两者都先请求停止再输出日志。
- 两次运行之间至少停止2000ms；完成或中止后清除选择并丢弃待处理输入，必须重新SET再START。运行中只接受STOP/!，不排队保存其他指令。
- USB断开被检测到时停止并清除选择。运动时限在loop与PWM中断侧分别检查；USB打印阻塞时中断侧仍请求停止。这是软件限制，不是硬件隔离或对系统/中断故障的保证。
- 串口115200，打印方向、M1、D16/D17、指令占空比、运行时限和停止原因。没有电流传感器，不输出伪造的电流读数，不自动执行堵转。

以下仅为将来使用说明，本轮不发送：

```text
SET FWD 25
START
STOP
```

实际一次运行会在3秒上限自动结束；STOP不需要等满3秒。低占空比不保证能启动。3秒能否取得稳定电流取决于仪表响应及电机负载，不能仅凭延长窗口认定稳态。

## 编译命令

```text
pio run -e giga_running_current
```

没有上传命令或端口固定值；未来烧录前需重新识别端口。原COM13的自动程序不会因本轮编译而被替换，现有串口连接不操作。

## 电流测量尚未获确认

万用表型号、电流孔/量程/保险丝、电机额定和启动电流、适配器输出规格仍为未知。不能核定接表通电是否安全；本轮不开始测量。需现场核对这些额定参数及保护条件后，再考虑烧录和由用户自行启动。

测量点、仪表要求和教师监督的锁轴方案沿用 `CURRENT_MEASUREMENT_PLAN.md`；数值记录见 `CURRENT_MEASUREMENT_RECORD.md`，继续留空。其“原程序每档约1秒”指原自动程序；新独立程序是单档3秒上限，未执行。

软件PWM的实际波形、停止响应延迟和测量读数均未现场验证。100%占空比为持续单向驱动，不再有500Hz开关边沿。

## 编译与保留结果（2026-12-02）

- `pio run -e giga_running_current`：SUCCESS，无编译错误。RAM45536/523624 B，Flash97960/786432 B；日志 `records/build-running-current.txt`。
- `pio run -e giga_dc_motor`：SUCCESS，确认添加源码筛选后原环境仍可编译，未将新旧入口同时链接。RAM45536 B，Flash97464 B；日志 `records/build-original-environment-after-running-current.txt`。
- 旧构建缓存中未找到原bin/elf，未将重建产物冒称为原二进制；现已另存 `backups/before-running-current/rebuilt-auto-firmware.bin`。原源码及原实验日志的内容校验不变。
- 原platformio.ini已备份；现有配置仅新增默认环境、分别筛选入口及新环境。原 `src/main.cpp` 未改动。
- 本轮仅编译，不烧录、不复位、不打开或关闭串口，不发送任何控制指令。此新版本没有硬件运行日志。
