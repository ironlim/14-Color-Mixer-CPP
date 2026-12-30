how it work:
simple c++17 color mixer app made with qt6 on windows.
it got 14 base colors (red, orange, yellow, green, blue, purple, pink, brown, gray, black etc) each with a slider.
when u drag any slider it mix all the colors together in real time using weighted average and show the result hex code.
u can also click the hex code to copy it.

how to build:
need qt6 (core, gui, widgets) and cmake 3.16+.
mkdir build && cd build
cmake ..
cmake --build .
output is 14-ColorMixer.exe inside build folder.
