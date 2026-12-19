# Embedded System Modeling — Final Project

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | Parallel non-maximum suppression in the Canny Edge Decoder pipeline |
| **Status** | `submitted — 100/100` · 19.6 FPS (target 30 FPS) |

## What I did

[`canny.txt`](canny.txt): Frame delay and throughput before and after adding the second NMS module, and the new pipeline bottleneck.

`Magnitude_X_Y` sends frames alternately to `Non_Max_Supp` and `Non_Max_Supp2`, and
`Apply_Hysteresis` reads them back in the same order. NMS is no longer the bottleneck;
`Apply_Hysteresis` (50.9 ms per frame) now limits the throughput.

## Helper files

| File | Purpose |
|---|---|
| [`canny.cpp`](canny.cpp) | Final model with both NMS modules |
| [`Makefile`](Makefile) | Build rules |

The input frames in `video/` are not included; see [What's not here](../README.md#whats-not-here).
