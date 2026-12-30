# Module 08 — Motion Pool

## My personal record

I am Mei Zhengyong ([@SuYLanM](https://github.com/SuYLanM)). My goal was to make a physical cue feel predictable in our 3D billiards game. A player should be able to turn the cue, pause to line up a shot and then strike once, without an adjustment accidentally moving the cue ball.

[Final Project](https://github.com/SuYLanM/Motion-Pool) · [Course requirements](https://github.com/iotempire/iotempire-teaching/blob/main/full-classes/hsbi-sensors-actuators-10d/modules/08-final-project.md)

### My actual contribution

- **Game testing.** I tested the browser game with the StickS3 mounted on the cue. I checked whether the virtual cue followed a twist, whether pressing A held the direction and whether the game waited for a deliberate forward stroke. I also checked what happened when the controller disconnected and came back.
- **Adapting the code to our hardware.** I used the motion traces from our mounting position to adjust the aiming and stroke logic. I kept shaft rotation available for aiming, used gravity-compensated acceleration along positive Y for the forward stroke and added a guard against rapid twisting during the draw. I also reduced the artificial backswing delay and changed the bridge to send a recognized shot immediately.
- **Collecting evidence.** I photographed the setup, saved sensor readings and shot logs, and recorded the gameplay video. I used the event IDs and timestamps to compare the controller input with the browser response. The downloadable records below include the data and video.
- **Final presentation.** I focused on how to play. I showed how to select StickS3 Controller, hold the cue still for calibration, rotate to aim, press A to lock, draw back and push forward. I explained how the player can check the power and score, wait for the balls to stop and use B to recalibrate.

### How our team divided the work

| Member and individual record | Contribution |
|---|---|
| [Mei Zhengyong](https://github.com/SuYLanM/-iot-portfolio-mei-zhengyong/tree/main/Module08) | Maintained this project repository, adapted game control to the mounted StickS3, tested the browser game and recorded photographs, data and the demo video. Presented the controls and main features. |
| [Gao Xinyu (Felix)](https://github.com/Felix-Gaoxinyu/iot-portfolio/tree/main/Module08) | Wired the MiniKit, level shifter and HUB75, investigated latency and checked the IMU axes against cue rotation and forward motion. |
| [Yu Zhenning](https://github.com/LudwigMo/sensorik-aktorik-portfolio/blob/main/Module08/README.md) | Explored Unreal Engine 5 and Blender, prepared and imported 3D models, helped develop and test the second prototype, and reviewed requirements and integration options. |
| [Feng Haocheng](https://github.com/HaochengFeng1217/sensors-portfolio/tree/main/Module08) | Built the second browser game and its USB and Direct Wi-Fi bridges, implemented two-player feedback and documented aim, stroke and timing measurements. |

[Team record and prototype comparison](https://github.com/SuYLanM/Motion-Pool/blob/main/docs/team.md)

### Architecture and safe state

The battery-powered StickS3 reads the BMI270 over I²C at 0x68. It sends motion data by ESP-NOW to the MiniKit. A Python bridge reads the MiniKit’s USB serial stream and passes events to the browser over a local WebSocket. The game sends status and score back through the bridge to the MiniKit, which drives the HUB75 panel. The low-power game profile leaves the Grove distance sensor off.

The game rejects stale or invalid motion input and blocks another shot while the balls are moving. After a disconnect, the player must lock aim again and make a fresh stroke. This matters when a controller loses power halfway through a draw.

### Shared measurements and fault tests

These are observations from our team’s tests. I used them to decide what to change and what to show during the demonstration.

| Test | Observation | What I concluded |
|---|---|---|
| Twist during preparation | The game registered 17.3% power before the intended push. | I needed to separate rotation from forward motion before accepting a shot. |
| Repeat after the change | The ball stayed still during the locked twist. A deliberate stroke registered 74.8% in a follow-up trial. | The revised logic handled this sequence. The percentage is relative game power, not a calibrated force. |
| Disconnect and restart | The shot count stayed at 11 and the cue ball remained still. | Reconnecting did not replay the interrupted action in this test. |
| Software response | In one trial the browser accepted the shot after 5 ms and first reported ball motion after 67 ms, both measured from bridge dispatch. | These timestamps cover only part of the delay experienced by the player. |

## Study log

**Stakeholder and requirements.** Our intended user was a player trying the game with a physical cue. I translated that into checks for controllable aiming, a stable lock, one shot per stroke, visible feedback and safe recovery after signal loss.

**Team and track.** Our four-person team used Track A with local control. Yu and Feng explored a second game prototype with USB and Direct Wi-Fi. Felix and I worked across the hardware and game boundary. His mounting checks helped me choose the motion signals to use in the software. My role covered game testing, code adaptation, evidence collection and the operating demonstration.

### Study log and evidence

| Stage | What I did | Evidence |
|---|---|---|
| Establish a baseline | Compared stationary, rotation, pullback and forward traces before tuning the detector. | [Stroke data and test records](https://github.com/SuYLanM/Motion-Pool/blob/main/submission/Motion-Pool-Stroke-Detection-Data.zip) |
| Refine and retest | Reproduced an early shot, adjusted the guard and checked recovery after disconnection. | [Source and firmware](https://github.com/SuYLanM/Motion-Pool/blob/main/submission/Motion-Pool-Source.zip) · [Test notes](https://github.com/SuYLanM/Motion-Pool/blob/main/submission/Motion-Pool-Individual-Portfolio.md) |
| Demonstrate the system | Recorded gameplay and presented the controls in the order a new player uses them. | [Demo video](https://github.com/SuYLanM/Motion-Pool/blob/main/submission/Motion-Pool-Demo-Clip.mp4) · [Presentation](https://github.com/SuYLanM/Motion-Pool/blob/main/submission/Motion-Pool-Presentation.pptx) |

## My reflection

The most useful test was the one where I had no intention of shooting. I was adjusting the cue when the ball moved. The game displayed a plausible power value, so looking at the screen alone would have hidden the problem. Reading the trace in time order showed that the event came before the forward push. From then on, I included a pause and a twist in my test routine and checked that the ball stayed still.

Preparing the presentation also changed how I judged the interface. When I explained the controls step by step, I needed a visible way to tell the player when calibration was complete, when the direction was locked and when another stroke was allowed. Those transitions gave me concrete checks for the next test run.

I would repeat the same slow, medium and fast strokes with several players, count missed and accidental shots, and compare the spread of the game-power values. I would also film the cue, screen and panel together to measure the delay a player actually sees. The software logs alone cannot answer that question.
