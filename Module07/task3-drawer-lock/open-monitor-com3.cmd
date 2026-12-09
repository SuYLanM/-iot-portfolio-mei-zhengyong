@echo off
title Drawer Lock - COM3 - Temperature Only
cd /d "%~dp0"
echo Temperature-only commissioning monitor. No PULSE or START is sent automatically.
echo Confirm the port again before reusing this launcher on another day.
pio device monitor -p COM3 -b 115200 --dtr 0 --rts 0 -f log2file
