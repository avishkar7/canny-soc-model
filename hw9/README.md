# Embedded System Modeling — HW9: Throughput Optimization

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | Throughput optimization of the Canny Edge Decoder |
| **Assignment** | Assignment 9 handout (not included) · due December 2, 2026, 6pm |
| **Status** | `submitted — 100/100` |

## What I did

[`src/canny.txt`](src/canny.txt): Stage timings for each optimization flag and the speedups, frame delay and throughput of every model, the fixed-point NMS change, and the ImageDiff check.

## Helper files

| File | Purpose |
|---|---|
| [`src/canny.cpp`](src/canny.cpp) | Final model (same as step 3) |
| [`src/cannyA9_step1.cpp`](src/cannyA9_step1.cpp) | A8 pipelined model as the baseline |
| [`src/cannyA9_step2.cpp`](src/cannyA9_step2.cpp) | Stage delays scaled by the measured `-O3` speedups |
| [`src/cannyA9_step3.cpp`](src/cannyA9_step3.cpp) | Fixed-point non-maximum suppression |
| [`src/Makefile`](src/Makefile) | Build rules |
