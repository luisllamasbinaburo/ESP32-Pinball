# Pinball desktop simulator

Build from the root with CMake 3.16 or later and a C++17 compiler.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/tools/simulator/scene_sim tools/simulator/frames
~~~

For Visual Studio use build/tools/simulator/Release/scene_sim.exe. For MinGW on Windows add -G "MinGW Makefiles" to the configure command.

The desktop simulator uses an automatic player that watches the ball height and direction. The sketch reads the physical buttons.

The optional directory argument selects the output folder. The simulator writes 160 numbered PPM frames at 50 ms intervals and four named stills. Matching files are overwritten.

On Windows, run ./tools/simulator/make_images.ps1 in PowerShell with ImageMagick 7 on PATH to generate the GIF and PNGs in docs/images.

The tests cover bumper scoring, ball bounds, drains and restarting after game over. They also compare results across frame intervals, verify byte order and check partial strips with buffer guards at both output sizes. They expect the default settings in Config.h.
