how it work:
simple c++17 color mixer app made with qt6 on windows.
it got 14 base colors (red, orange, yellow, green, blue, purple, pink, brown, gray, black etc) each with a slider.
when u drag any slider it mix all the colors together in real time using weighted average and show the result hex code.
u can also click the hex code to copy it.

recent updates:
- updated / built with newer qt6 (6.10.2) and visual studio 2026 (cmake)
- removed instagram button and unused code
- removed comments from source files
- changed about dialog text to casual test project note (removed copyright)

how to build:
need qt6 (core, gui, widgets) and cmake 3.16+.
mkdir build && cd build
cmake ..
cmake --build . --config Release
output is 14ColorMixer.exe inside build/Release folder.
