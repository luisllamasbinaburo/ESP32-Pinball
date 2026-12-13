# ESP32-Pinball

Star Club is a vintage-style pinball game for ESP32 with two independent flippers, illuminated bumpers and three balls.

<p align="center"><img src="docs/images/demo.gif" width="275" alt="Star Club is a vintage-style pinball game for ESP32 with two independent flippers, illuminated bumpers and three balls."></p>

![ESP32](https://img.shields.io/badge/platform-ESP32-blue)
![M5StickC Plus](https://img.shields.io/badge/device-M5StickC%20Plus-orange)
![Arduino](https://img.shields.io/badge/framework-Arduino-00979D)
![License](https://img.shields.io/badge/license-Apache--2.0-blue)

## Controls

Hold A for the left flipper and B for the right. Release to lower the flipper. The first ball launches automatically. After the third drain, hold both buttons to start again.

| Flippers | Table |
|---|---|
| ![Flippers](docs/images/action.png) | ![Table](docs/images/late.png) |

## How it works

The solver advances in 5 ms increments. It projects the ball onto the nearest point of each rail or flipper and applies a normal impulse. A rising flipper adds more speed near the tip. Four bumpers award 100 points each and the middle one awards 250. A lit bumper has a short cooldown before it can score again.

The ESP32 draws each frame in C++ on a 135 × 240 RGB565 canvas. The canvas uses 64,800 bytes. Two eight-row DMA strips let the sketch prepare one strip while the previous strip travels to the display. The Core2 scales the canvas during transfer.

Edit [Config.h](Pinball/Config.h) to change Gravity (default 330), backlight brightness and the frame cap. The default 25 ms minimum frame time caps refresh at 40 FPS.

## Hardware and setup

| Board | Portrait output |
|---|---|
| M5StickC Plus | Native 135 × 240 |
| M5Stack Core2 | 180 × 320 centred on 240 × 320 |

1. Install the M5Stack board package in Arduino IDE and select your board.
2. Install [M5Unified](https://github.com/m5stack/M5Unified) and [M5GFX](https://github.com/m5stack/M5GFX) at version 0.3.1.
3. Open [Pinball.ino](Pinball/Pinball.ino), select the serial port and upload.
4. Open the serial monitor at 115200 baud for memory usage and frame timing.

To compile with local library copies, start in a fresh checkout with Git, Arduino CLI and m5stack:esp32 2.0.8 installed.

~~~sh
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5GFX.git build/M5GFX
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5Unified.git build/M5Unified
arduino-cli compile --fqbn m5stack:esp32:stickc_plus --library build/M5GFX --library build/M5Unified Pinball
arduino-cli compile --fqbn m5stack:esp32:core2 --library build/M5GFX --library build/M5Unified Pinball
~~~

Physical display timing and button response still need testing on a device.

## Desktop simulator

The [simulator](tools/simulator/README.md) runs the same scene code as the ESP32. The desktop simulator uses an automatic player that watches the ball height and direction. The sketch reads the physical buttons.

With CMake, a C++17 compiler and ImageMagick 7 on PATH, run the following in PowerShell.

~~~powershell
./tools/simulator/make_images.ps1
ctest --test-dir build -C Release --output-on-failure
~~~

## Project structure

~~~text
Pinball/
├── Pinball.ino    Display, DMA, controls and serial diagnostics
├── Config.h       Shared settings
├── Canvas.h       Pixel drawing and display scaling
└── Scene.h / .cpp Simulation and rendering
tools/simulator/   Desktop demo and image export
tests/             CTest checks
docs/images/       Generated GIF and PNGs
~~~

## License

[Apache License 2.0](LICENSE). Based on the display and simulator code from [ESP32-SolarFlare](https://github.com/luisllamasbinaburo/ESP32-SolarFlare) and bitmap alphabet from [ESP32-EnterpriseD](https://github.com/luisllamasbinaburo/ESP32-EnterpriseD) by [Luis Llamas](https://www.luisllamas.es).
