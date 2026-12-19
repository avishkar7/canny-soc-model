# Embedded System Modeling — HW3: SystemC Language & Simulation

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | Introduction to SystemC Language and Simulation |
| **Assignment** | Assignment 3 handout (not included) · due October 21, 2026, 6pm |
| **Status** | `submitted — 100/100` |

## What I did

[`src/README.txt`](src/README.txt): Module structure, the clock-edge sensitivity chosen for each module, and the observed simulation output.

## Helper files

| File | Purpose |
|---|---|
| [`src/main.cpp`](src/main.cpp) | `sc_main`: builds the top module and runs the simulation |
| [`src/top.h`](src/top.h) | Top module binding stimulus, multiplier and monitor |
| [`src/stim.cpp`](src/stim.cpp) | Stimulus module, with header `stim.h` |
| [`src/mult.cpp`](src/mult.cpp) | Multiplier module, with header `mult.h` |
| [`src/mon.cpp`](src/mon.cpp) | Monitor module, with header `mon.h` |
| [`src/Makefile`](src/Makefile) | Build rules |
