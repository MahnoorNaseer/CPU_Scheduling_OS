# CPU Scheduling Simulator (C++)

## Overview
This project is a CPU Scheduling Simulator implemented in C++. It demonstrates various Operating System CPU scheduling algorithms with a colored terminal-based Gantt chart visualization.

The program allows users to input processes and select a scheduling algorithm to simulate execution.

---

## Algorithms Implemented

### 1. First Come First Serve (FCFS)
- Processes executed in order of arrival time.
- Non-preemptive.

### 2. Shortest Job First (SJF)
- Non-preemptive scheduling.
- Process with smallest burst time selected next.

### 3. Shortest Remaining Time First (SRTF)
- Preemptive version of SJF.
- Process with least remaining time is executed.

### 4. Priority Scheduling
- Process selected based on priority value.
- Lower value indicates higher priority.

### 5. Round Robin (RR)
- Time-slicing using quantum.
- Ensures fair CPU allocation among processes.

---

## Features

- Interactive user input for processes
- Supports Arrival Time, Burst Time, Priority
- Multiple CPU scheduling algorithms
- Colored Gantt chart visualization in terminal
- Displays:
  - Waiting Time (WT)
  - Turnaround Time (TAT)
  - Response Time (RT)

---

## Input Format

For each process:
- Arrival Time
- Burst Time
- Priority

User then selects scheduling algorithm.

---

## Output

- Colored Gantt Chart
- Table showing:
  - Process ID
  - Waiting Time
  - Turnaround Time
  - Response Time

---

## Technologies Used

- C++
- Standard Template Library (STL - basic usage)
- Console ANSI colors for visualization

---

## How to Run

### Compile:
```bash
g++ final_code.cpp -o cpu