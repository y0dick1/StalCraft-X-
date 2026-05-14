#!/bin/bash
OUTPUT="menu.exe"
g++ *.cpp Imgui/*.cpp -o $OUTPUT \
    -I./Imgui -I./include -L. \
    -lglfw3 -lopengl32 -lgdi32 -luser32 -ldwmapi

if [ $? -eq 0 ]; then
    ./$OUTPUT
fi