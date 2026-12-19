# Embedded System Modeling — HW6: Structural DUT & Algorithm Profiling

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | Structural DUT module and algorithm profiling |
| **Assignment** | Assignment 6 handout (not included) · due November 11, 2026, 6pm |
| **Status** | `submitted — 100/100` |

## What I did

[`src/canny.txt`](src/canny.txt): Producer/consumer of every variable used to split the DUT into leaf modules, the function-call tree, and the `gprof` profiling results.

## Helper files

| File | Purpose |
|---|---|
| [`src/canny.cpp`](src/canny.cpp) | Structural DUT model with one leaf module per Canny stage |
