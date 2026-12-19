# Embedded System Modeling — HW1: Setup & the Canny Edge Detector

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | Setup and Introduction to Application Example |
| **Assignment** | Assignment 1 handout (not included) · due October 7, 2026, 6pm |
| **Status** | `submitted — 100/100` |

## What I did

[`src/canny.txt`](src/canny.txt): Server setup (VS Code Remote SSH, XQuartz X11 forwarding), how `canny.src` was split into C files, and the function-call tree of the detector.

## Helper files

| File | Purpose |
|---|---|
| [`src/canny_edge.c`](src/canny_edge.c) | Detector entry point, split from `canny.src` |
| [`src/hysteresis.c`](src/hysteresis.c) | Hysteresis thresholding, split from `canny.src` |
| [`src/pgm_io.c`](src/pgm_io.c) | PGM image read/write, split from `canny.src` |
| [`src/canny.c`](src/canny.c) | All three files merged into one program |
| [`src/canny_edge.h`](src/canny_edge.h) | Header for `canny_edge.c` |
| [`src/hysteresis.h`](src/hysteresis.h) | Header for `hysteresis.c` |
| [`src/self_note.txt`](src/self_note.txt) | Personal copy of the notes in `canny.txt` |
