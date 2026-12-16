# Module 08 — Motion Pool
## Individual portfolio entry

Motion Pool lets a player aim and shoot in a browser-based 3D pool game using a physical cue fitted with a battery-powered M5StickS3. The MiniKit receives the cue data over ESP-NOW, forwards it to the laptop, and drives the HUB75 display. This was a team project. My own responsibilities were implementing project code, debugging the browser application, and presenting the system.

### What I worked on

I worked on the software path between the controller data and the game. I debugged the connection state, aiming lock, shot events, and the game’s response in the browser. I also prepared the presentation and explained how the sensor readings reach the game and how game state reaches the LED panel.

I learned to separate failures along that path. A wireless link can be up while individual IMU readings are invalid. The browser can acknowledge a shot command before the simulation reports ball motion. I used the shot ID and timestamps to connect each observation to a specific event. This helped me describe the system’s responsiveness without treating a software timestamp as the moment the player first sees the ball move.

### What changed after testing

An early real shot fired during a fast twist of the cue, before the intended forward push. The log showed a 17.3% game-power event. We used the sensor trace to refine the game’s cue profile around gravity-compensated acceleration along the mounted Y axis. We also added a guard against rapid twist during the draw. In the follow-up test, the cue ball stayed still while the aim was locked and the cue was swung and twisted. I used this example in the presentation because it shows how an observed failure changed the code.

We also reduced the delay from the game’s artificial backswing and changed the bridge to dispatch control events as they became ready. In one real retest, the logged interval from the bridge sending a shot to the first game reply reporting ball motion was 67 ms. The result covers that software interval. Measuring from physical cue motion to the first visible frame would require synchronized video.

### Reflection

I learned that a responsive interface needs explicit rules for accepting input and for recovering from a fault. After reconnecting, Motion Pool returns to aiming and waits for a new lock and stroke. During our disconnect test, the shot count stayed at 11 and the cue ball did not move. In future work, I would compare several measured stroke speeds and film the cue, the screen and the panel together to measure the delay the player experiences.

### Evidence

- [Project materials and test evidence](README.md)
- [Stroke data archive](Motion-Pool-Stroke-Detection-Data.zip)
- [Presentation](Motion-Pool-Presentation.pptx)
