@echo off

mkdir wslG++Build

pushd wslG++Build
    wsl g++ -std=c++20 -Wall -Wextra -Wpedantic ^
    -fsanitize=address,undefined ^
    -g ../main.cpp -o main
popd

wsl ./wslG++Build/main

pause