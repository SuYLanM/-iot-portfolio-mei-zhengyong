# Reflection 06 — Follow the signal all the way to the pixels

> I reconstructed this entry from archived source, photographs and attributed partner records. Reviewed 2026-12-11, not a lab date; personal interpretation and interactions need confirmation.

## Take-away

I want to remember that a matrix is a scanned display, not a larger addressable strip. Wiring, row timing, power and the application all affect the result. Receiving a sensor value is also not enough: I must follow it through to the pixels before claiming an interaction.

## What was good?

My [runner record](../Module06/task3-play/README.md) contains two compiled and uploaded projects, ready/game-over photographs and a short demonstration. Separating StickS3 input from MiniKit rendering gave me a clear UART boundary to inspect, while the game retained a 48/255 brightness cap.

## What was difficult?

The saved partner configurations describe different tests. The panel reference displays white at 191/255 rather than the photographed corner pattern. The breathing source stores received hue but never redraws with it. I should not infer matching firmware or working tilt-controlled colour from a screenshot or parameter message alone.

## Exploration and show stoppers

I have an 8.7-second runner video, not the complete 30-second jump/reset demonstration. My own panel-current ceiling and microphone/tilt trials remain unverified. The partner power table helps me understand the method, but its maximum does not establish a safe limit for my panel.

## Interaction with peers and instructors

I used LudwigMo's attributed Task 1/2 material as reference. Felix is my pod partner, but I still need to confirm his task-specific role and any feedback received. I cannot claim a classroom exchange or instructor approval from repository contents alone.

## How did you verify AI suggestions?

I used Codex for development and documentation, then compared claims with source constants, UART mappings and original media. Checking the [breathing implementation](../Module06/task2-breathe/README.md) exposed the missing hue redraw. I kept measured partner values separate from my tests and retained the lower game brightness.

## Help and extra work

I organized project links and attributed evidence with Codex assistance. A later documentation PR prepared material for Felix's portfolio; it is not evidence that he operated the rig or that a teaching discussion occurred.

## Self-assessment against learning goals

My [six-goal map](../Module06/README.md#learning-goals) supports the panel architecture, scan explanation and game concept. Own power measurements, complete sensor-to-light verification and a longer interaction demonstration remain open. I should fill those evidence gaps before claiming full practical completion.
