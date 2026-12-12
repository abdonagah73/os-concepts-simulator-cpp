# Operating Systems Core Algorithms Simulator (C++)

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Dependencies](https://img.shields.io/badge/Dependencies-None%20(STL%20Only)-2E7D32?style=flat-square)
![Algorithms](https://img.shields.io/badge/OS%20Algorithms-10%20Implemented-B86B35?style=flat-square)
![License](https://img.shields.io/badge/Course-Operating%20Systems%20(HNU)-333F50?style=flat-square)

A self-contained, single-file **C++17 interactive CLI simulator** implementing **10 foundational Operating Systems algorithms** across three core kernel subsystems: **CPU Scheduling** (with proportional ASCII Gantt charts), **Contiguous Memory Allocation**, and **Banker's Deadlock Avoidance Algorithm**.

Built for the **Operating Systems Course** at **Helwan National University — Faculty of Engineering** under the supervision of **Dr. Samar Ashraf**.

---

## Features & Implemented Algorithms

| Subsystem | Implemented Algorithms | Key Capabilities |
| :--- | :--- | :--- |
| **1. Process Management** | Add, Display, Delete Processes | Interactive table view, strict input validation (`AT >= 0`, `BT > 0`, `Priority >= 0`), automatic sequential PID renumbering after deletion |
| **2. CPU Scheduling (6)** | **FCFS**, **SJF**, **SRTF**, **Priority Non-Preemptive**, **Priority Preemptive**, **Round Robin** | Computes `CT`, `WT`, `TAT`, `Average Waiting Time`, `Average Turnaround Time`, handles `IDLE` CPU gaps, coalesces adjacent same-PID slices, and renders scaled ASCII Gantt charts |
| **3. Memory Allocation (3)** | **First Fit**, **Best Fit**, **Worst Fit** | Reuses identical memory block and request arrays across all three strategies, reports per-request status (`Allocated` / `Not enough space`), and displays remaining free space per block |
| **4. Deadlock Avoidance (1)** | **Banker's Safety Algorithm** | Validates `Maximum >= Allocation`, derives and prints the `Need` matrix (`Max - Allocation`), and verifies whether a complete **SAFE STATE** sequence exists |

---

## Build & Run

Requires any ISO **C++17** compiler (`g++`, `clang++`, or `MSVC`) — **zero external libraries**.

```bash
# Compile with warnings enabled
g++ -std=c++17 -O2 -Wall -Wextra os_simulator.cpp -o os_simulator

# Run on Windows (PowerShell)
.\os_simulator.exe

# Run on Linux / macOS
./os_simulator
```

---

## Live Terminal Execution Screenshots

All screenshots below were captured directly from compiling and running `os_simulator.cpp` with GCC (`-std=c++17 -O2 -Wall`).

### 1. Build, Main Menu & Process Table Setup

Adding a 4-process benchmark (`P1(AT=0, BT=8, Pr=3)`, `P2(AT=1, BT=4, Pr=2)`, `P3(AT=2, BT=9, Pr=1)`, `P4(AT=3, BT=5, Pr=4)`):

![Main Menu and Process Table](screenshots/01-main-menu-and-processes.png)

### 2. CPU Scheduling Metrics & Coalesced ASCII Gantt Charts

Running **FCFS**, **SRTF**, and **Round Robin (`q = 3`)** on the identical 4-process workload:

![CPU Scheduling and Gantt Charts](screenshots/02-cpu-scheduling-gantt.png)

#### Verified Benchmark Summary Across All 6 CPU Schedulers

| Algorithm | Average Waiting Time (AWT) | Average Turnaround Time (ATAT) | Coalesced Gantt Execution Order |
| :--- | :---: | :---: | :--- |
| **FCFS** | `8.75` | `15.25` | `P1[0-8] → P2[8-12] → P3[12-21] → P4[21-26]` |
| **SJF** | `7.75` | `14.25` | `P1[0-8] → P2[8-12] → P4[12-17] → P3[17-26]` |
| **SRTF** | **`6.50`** | **`13.00`** | `P1[0-1] → P2[1-5] → P4[5-10] → P1[10-17] → P3[17-26]` |
| **Priority (Non-Preemptive)** | `10.00` | `16.50` | `P1[0-8] → P3[8-17] → P2[17-21] → P4[21-26]` |
| **Priority (Preemptive)** | `10.00` | `16.50` | `P1[0-1] → P2[1-2] → P3[2-11] → P2[11-14] → P1[14-21] → P4[21-26]` |
| **Round Robin (`q = 3`)** | `13.50` | `20.00` | `P1[0-3] → P2[3-6] → P3[6-9] → P4[9-12] → P1[12-15] → P2[15-16] → P3[16-19] → P4[19-21] → P1[21-23] → P3[23-26]` |

### 3. Contiguous Memory Allocation (First Fit, Best Fit & Worst Fit)

Evaluated on blocks `[100, 500, 200, 300, 600]` KB and requests `[212, 417, 112, 426]` KB — **Best Fit** allocates all 4/4 requests (`100%`), while **First Fit** and **Worst Fit** allocate 3/4 due to external fragmentation:

![Memory Allocation Comparison](screenshots/03-memory-allocation.png)

### 4. Banker's Deadlock Avoidance Algorithm (Safe & Unsafe States)

Verified on both a classic 5-process, 3-resource **SAFE STATE** (`P1 -> P3 -> P4 -> P0 -> P2`) and a 3-process, 2-resource **UNSAFE STATE**:

![Banker's Algorithm Safe and Unsafe Verification](screenshots/04-bankers-algorithm.png)

---

## Complexity Overview

| Module / Algorithm | Time Complexity | Auxiliary Space |
| :--- | :---: | :---: |
| Non-Preemptive (`FCFS`, `SJF`, `Priority NP`) | `O(n²)` | `O(n) + gantt` |
| Preemptive (`SRTF`, `Priority P`) | `O(T · n)` | `O(n) + gantt` |
| `Round Robin` (quantum `q`) | `O((T / q) · n)` | `O(MAX_QUEUE)` |
| `First Fit` / `Best Fit` / `Worst Fit` | `O(R · B)` | `O(R + B)` |
| `Banker's Safety Algorithm` | `O(n² · m)` | `O(n · m)` |

---

## Repository Structure

```text
os-concepts-simulator-cpp/
├── os_simulator.cpp
├── README.md
└── screenshots/
    ├── 01-main-menu-and-processes.png
    ├── 02-cpu-scheduling-gantt.png
    ├── 03-memory-allocation.png
    └── 04-bankers-algorithm.png
```

---

## Academic Project Team

- **University:** Helwan National University — Faculty of Engineering
- **Course:** Operating Systems
- **Supervised by:** Dr. Samar Ashraf

| Team Member | Student ID |
| :--- | :---: |
| Abdelrahman Mohamed Nagah Ibrahem | `921230076` |
| Alaa Gamal Arafa Ali | `921240033` |
| Mohamed Masoud Mohamed Abdelrahman | `921240181` |
| Habibatallah Mohamed Khalifa El-Senousy | `921240052` |
| Karim Khaled Mahmoud Abdellatif | `921240147` |
