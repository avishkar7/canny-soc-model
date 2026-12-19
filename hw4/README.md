# Embedded System Modeling — HW4: From Image to Video Stream Processing

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | From image to video stream processing |
| **Assignment** | Assignment 4 handout (not included) · due October 28, 2026, 6pm |
| **Status** | `submitted — 100/100` |

## What I did

[`canny.txt`](canny.txt): Frame choice, the sigma and stack-size changes, and how frame file names are generated in the code.

## Helper files

| File | Purpose |
|---|---|
| [`readme.txt`](readme.txt) | `ffmpeg` commands used to cut the video into frames and the `csh` loop that renamed them |
| [`src/canny.cpp`](src/canny.cpp) | Video-stream version of the detector |
| [`hw4/`](hw4/) | Copy of the files as turned in (`canny.cpp`, `canny.txt`, `readme.txt`) |
| [`cannycalibration/src/`](cannycalibration/src/) | Helper tools for picking Canny parameters: disassembly of the course `CannyCalibration` binary (`dis.txt`), a C++ rebuild of it, and two Python/OpenCV versions for local use |
