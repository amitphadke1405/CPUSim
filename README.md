# CPUSim

A CPU Scheduling and Cache Hierarchy Simulator written in C++.

## Features
- Shortest Job First (SJF) scheduling
- 3-level cache hierarchy (L1, L2, L3)
- FIFO cache eviction policy
- RAM fetch simulation
- Cache promotion on hits
- Terminal visualization of cache state at every cycle

## Input Format

TASK T1 BURST 5 MEM M1 M4 M7

## Cache Configuration

- L1 : 32 slots (4 cycles)
- L2 : 128 slots (12 cycles)
- L3 : 512 slots (40 cycles)
- RAM : Unlimited (200 cycles)

## Output

The simulator displays:

- Current running task at each cycle
- Cache hit/miss status at every memory request
- Current state of L1, L2, and L3 cache
- Final execution statistics

## Compilation

g++ main.cpp -o main

## Run

./main

(main.cpp can be compiled and run directly)