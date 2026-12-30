# Final Project

## Motion Pool

**[Watch the Motion Pool demo (MP4, 52.3 s)](https://raw.githubusercontent.com/SuYLanM/-iot-portfolio-mei-zhengyong/main/Final%20Project/submission/Motion-Pool-Demo-Clip.mp4)** · [Team responsibilities](docs/team.md) · [Slides](submission/Motion-Pool-Presentation.pptx)

| Member and individual record | Contribution |
|---|---|
| [Mei Zhengyong](https://github.com/SuYLanM/-iot-portfolio-mei-zhengyong/tree/main/Module08) | Maintained this project repository, adapted game control to the mounted StickS3, tested the browser game and recorded photographs, data and the demo video. Presented the controls and main features. |
| [Gao Xinyu (Felix)](https://github.com/Felix-Gaoxinyu/iot-portfolio/tree/main/Module08) | Wired the MiniKit, level shifter and HUB75, investigated latency and checked the IMU axes against cue rotation and forward motion. |
| [Yu Zhenning](https://github.com/LudwigMo/sensorik-aktorik-portfolio/blob/main/Module08/README.md) | Explored Unreal Engine 5 and Blender, prepared and imported 3D models, helped develop and test the second prototype, and reviewed requirements and integration options. |
| [Feng Haocheng](https://github.com/HaochengFeng1217/sensors-portfolio/tree/main/Module08) | Built the second browser game and its USB and Direct Wi-Fi bridges, implemented two-player feedback and documented aim, stroke and timing measurements. |

The release below uses ESP-NOW and HUB75. The second prototype has its own measurement records linked in the team document.

Motion-controlled 3D billiards with StickS3, ESP-NOW, MiniKit and HUB75.

Extract [Motion-Pool-release.zip](Motion-Pool-release.zip) on Windows. The game and shared Sensor Lab bridge are included. Install Node.js 24.15+ and Python 3.11, run the game npm.cmd install and sensor-lab setup-sensor-lab.cmd, then double-click start-motion-pool.cmd. Connect MiniKit via USB and power on StickS3. Hold still for calibration, press A to lock aim, then pull back and push forward to shoot.

The low-power StickS3 firmware used in development has Grove disabled. Firmware and hardware setup are documented in the game README and firmware directories in the source archive. The game supports keyboard and mouse as well.

## Final project materials

- [Submission overview and system boundary](submission/README.md)
- [Complete source code and firmware](submission/Motion-Pool-Source.zip)
- [English slide deck](submission/Motion-Pool-Presentation.pptx)
- [Motion Pool demo video](submission/Motion-Pool-Demo-Clip.mp4)
- [Stroke detection data and test evidence](submission/Motion-Pool-Stroke-Detection-Data.zip)
- [Individual portfolio entry](submission/Motion-Pool-Individual-Portfolio.md)
