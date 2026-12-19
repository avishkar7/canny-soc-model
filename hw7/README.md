# Embedded System Modeling — HW7: Performance Measurement on a Reference Platform

> Part of [canny-soc-model](../README.md).

| | |
|---|---|
| **Topic** | Performance measurement on a reference platform |
| **Assignment** | Assignment 7 handout (not included) · due November 18, 2026, 6pm |
| **Status** | `submitted — 100/100` |

## What I did

[`src/canny.txt`](src/canny.txt): Per-stage run time on the reference platform (crystalcove), sums and averages over all frames.

## Helper files

| File | Purpose |
|---|---|
| [`src/canny.cpp`](src/canny.cpp) | Detector with timing measurement in every stage |
| [`src/total_time.txt`](src/total_time.txt) | Raw per-image, per-function timing log behind the numbers in `canny.txt` |
