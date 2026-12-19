# canny-soc-model

My coursework for **Embedded System Modeling (EECS 222, UC Irvine, Fall 2026)**.
The course takes one application, the **Canny edge detector**, and refines it
week by week: first a clean C/C++ specification, then a **SystemC** system-level
model, then a structural DUT with profiling, timing on a reference platform,
pipelining and parallel slicing, and finally throughput optimization of an
SoC-ready design.

Published with the instructor's permission.

## Assignments

| # | Topic |
|---|-------|
| [HW1](hw1/) | Setup and introduction to the Canny edge detector |
| [HW2](hw2/) | Clean C++ model with static memory allocation |
| [HW3](hw3/) | Introduction to SystemC language and simulation |
| [HW4](hw4/) | From image to video stream processing |
| [HW5](hw5/) | Test bench model (Stimulus, Platform, DUT, Monitor) |
| [HW6](hw6/) | Structural DUT module and algorithm profiling |
| [HW7](hw7/) | Performance measurement on a reference platform |
| [HW8](hw8/) | Pipelining and parallelization |
| [HW9](hw9/) | Throughput optimization (compiler flags, fixed-point NMS) |
| [Final](final/) | Parallel non-maximum suppression in the pipeline |

Each folder has a README with the topic, what I did, and the files involved.
The `canny.txt` file in each one records the steps, measurements and results.

## What's not here

- **Images and video.** Test images, video frames, edge outputs and the
  EngPlaza video are left out. The models expect them in a `video/` folder
  next to the source.
- **Assignment handouts** (PDFs) and compiled binaries.

## Credits

The detector is built on the Canny edge detector code by Mike Heath et al.,
University of South Florida:

> Heath, M., Sarkar, S., Sanocki, T., and Bowyer, K. *Comparison of Edge
> Detectors: A Methodology and Initial Study.* Computer Vision and Image
> Understanding, 69(1), 38–54, 1998.

Each assignment starts from the course's reference model for the week before,
with fixes by Prof. Rainer Dömer. The changes and write-ups for each assignment
are my own work.

## Building

The SystemC models need SystemC 2.3 or later. Each folder with a
`Makefile` builds with `make`. Set `SYSTEMC` in the Makefile to your SystemC
install (it points at `/opt/pkg/systemc-2.3.3`, the course server's path).
