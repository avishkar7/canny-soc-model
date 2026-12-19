# Embedded System Modeling — HW8: Pipelining & Parallelization

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | Pipelining and parallelization of the Canny Edge Decoder |
| **Assignment** | Assignment 8 handout (not included) · due November 25, 2026, 6pm |
| **Status** | `submitted — 100/100` |

## What I did

[`src/canny.txt`](src/canny.txt): Frame delay, throughput and simulated time of the model at each step, and what limits each one.

## Helper files

| File | Purpose |
|---|---|
| [`src/cannyA8_step1.cpp`](src/cannyA8_step1.cpp) | Timestamped stimulus and monitor for frame delay |
| [`src/cannyA8_step2.cpp`](src/cannyA8_step2.cpp) | Stage delays back-annotated with `wait()`, per-frame timing log |
| [`src/cannyA8_step3.cpp`](src/cannyA8_step3.cpp) | Monitor reports time between frames and throughput (FPS) |
| [`src/cannyA8_step4.cpp`](src/cannyA8_step4.cpp) | Pipelined model: kernel passed through BlurX to BlurY by FIFOs |
| [`src/cannyA8_step5.cpp`](src/cannyA8_step5.cpp) | BlurX and BlurY sliced into 4 parallel worker threads |
