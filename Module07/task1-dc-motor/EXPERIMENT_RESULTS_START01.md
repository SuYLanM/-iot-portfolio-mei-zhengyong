# Module07 Task 1 - DC Motor START 实验记录

日期：2026-12-02。控制器 Arduino GIGA R1 WiFi / M7；Didacta Mega-F5，M1，D16=A、D17=B；COM13，115200。引脚来自用户现场确认，不从旧资料冲突中猜选。

## 证据来源与归档范围

- 完整原始接收日志快照：`records/dc-motor-start01-com13-full.log`。保留准备状态、全部六条动作指令、五条间隔停止、最终停止、结束提示，以及随后START被忽略的提示，未删改字节或补写缺失行。
- 执行部分便于阅读的原始截取：`records/dc-motor-start01-com13-execution.log`，从第一条Forward开始，保留其后全部已捕获内容。
- 实时日志仍为 `logs/device-monitor-261202-133851.log`；本轮未重新打开串口、未发送任何命令、未关闭现有连接。归档是读取时点的快照，实时日志后续可能继续追加。
- 用户终端截图与日志的六个命令及最终停止行相符。截图显示输入回显START；PlatformIO log2file记录设备RX，不记录主机TX，因此没有把截图中的START人工插进原始串口日志。
- 准备阶段最初横幅/停止行前缀未完整捕获，已在前次记录说明，本轮不补造。
- 原始日志没有每行时间戳；文件名时间不是各动作的发生时间。1000ms、2000ms、500Hz为程序设定，不是仪器实测。
- 证据索引、字节数和SHA256：`records/dc-motor-start01-evidence.json`。

## 现场观察与串口证据分开记录

用户在被询问正反转、四档PWM变化及最终停转后，总体回答：**“都符合预期的变化”**。

这作为用户的定性现场观察：总体运动变化及停止符合预期。用户没有逐档提供单独的启动细节、旋转方向名称、转速数值或测量结果；下表不将程序打印当成机械运动证明，也不扩写成逐档量化测量。

| 顺序 | 程序指令 | 指令占空比 | 串口中的执行状态 | 机械观察来源 |
|---|---|---|---|---|
| 1 | Forward 正转极性 | 25% | Command后出现双LOW Stop，进入2000ms间隔 | 用户总体确认符合预期，未逐项详述 |
| 2 | Reverse 反转极性 | 25% | Command后出现双LOW Stop，进入2000ms间隔 | 同上；未记录顺/逆时针名称 |
| 3 | PWM Forward | 25% | Command后出现双LOW Stop，进入2000ms间隔 | 用户总体确认符合预期，无逐档定量值 |
| 4 | PWM Forward | 50% | Command后出现双LOW Stop，进入2000ms间隔 | 同上 |
| 5 | PWM Forward | 75% | Command后出现双LOW Stop，进入2000ms间隔 | 同上 |
| 6 | PWM Forward | 100% | Command后出现最终双LOW Stop和sequence completed | 同上 |

上述六条动作日志都包含 `Channel=M1; A=D16; B=D17`、`software PWM=500Hz`、`duration<=1000ms`。它们说明程序发布了相应指令，并推进到下一停止/结束状态；没有编码器、转速计或示波器反馈。

## 最终自动停止

日志实际包含：

```text
Stop: M1 D16=LOW D17=LOW; PWM=0%; command sequence completed; motion not measured
Test ended; no automatic repeat. START cannot restart this run.
START ignored: busy or single run already ended.
```

结论分两层：程序层面，序列正常结束并请求D16/D17双LOW、PWM0%，不是STOP中止或超时路径；后续START被拒绝，未自动重跑。现场层面，用户总体确认各项符合预期，涵盖最终停止；没有独立仪器测得的停转时间、轴位置或残余转速。

日志没有记录再次START输入的准确时刻或次数，只证明至少收到过一次被忽略的START；不从截图或程序推断更多输入过程。

## M1（D16/D17）H桥控制真值表

本表描述已烧录代码的输入命令。Forward/Reverse是电气极性命名，不能单凭表格指定机械顺时针/逆时针。

| D16（A） | D17（B） | 控制含义 | 本次证据 |
|---|---|---|---|
| LOW | LOW | Stop，双LOW停止请求，PWM0% | 五次动作间隔与最终停止均有日志 |
| HIGH | LOW | Forward的有效驱动相位 | 从代码得出，未逐相测量电压 |
| LOW | HIGH | Reverse的有效驱动相位 | 从代码得出，未逐相测量电压 |
| HIGH | HIGH | 本程序不使用 | 本次未测试，不列为已验证模式 |
| PWM | LOW | Forward调速，高相HIGH/LOW、低相LOW/LOW | 25/50/75/100%命令均有日志 |
| LOW | PWM | Reverse调速，高相LOW/HIGH、低相LOW/LOW | 本次仅25%命令有日志 |

在L293D非反相驱动、EN有效的模型下，双LOW将两电机端请求到低电位，属于制动式停止，不是高阻断电。未核实独立EN控制，不将其写成滑行/隔离关闭；双HIGH的板级行为没有在本实验中验证。

软件PWM命令为500Hz，25/50/75/100%分别为20时隙中的5/10/15/20个高时隙。100%时D16持续HIGH、D17持续LOW，不应理解成仍具有500Hz开关边沿。频率、实际电压和占空比未使用仪器核验。

## 未测数据及限制

- 电流、功率、转速、转矩、实际每项持续时间：未测。
- 堵转测试和堵转电流：未进行，不补造数据。
- 低占空比是否需要辅助启动、逐档速度增量、PWM与转速的线性关系：未单独记录，不从程序占空比推断。
- 本轮仅读取、核对和归档已有实验结果，未重新运行电机、未复位、未烧录、未发送START/STOP。
- Servo与Stepper项目保持不变；未提交GitHub。
