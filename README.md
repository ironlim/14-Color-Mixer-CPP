# 14-Color-Mixer-C-
Real-time Color Mixer (C++)
A real-time color mixing utility for Windows, built with C++ and the Qt 6 framework.

Environment
OS: Windows

Framework: Qt 6 (Core, Gui, Widgets)

Build Tool: CMake 3.16+

Compiler: C++17 support is required

How to Build
1.Create a build directory: mkdir build then cd build

2.Run CMake to configure the project: cmake .. (Note: Ensure that CMake can find your Qt 6 installation path.)

3.Compile the project: cmake --build . (After a successful compilation, the executable 14-ColorMixer.exe will be located in the build directory.)

Tech Stack
This project is written in C++17 and uses the Qt 6 framework for its graphical user interface.

The core color mixing functionality is achieved by a simple weighted average calculation.
