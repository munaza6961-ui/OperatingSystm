# NovaOS - Operating System Concepts Simulator

NovaOS is a C++17 and Qt 6 Widgets learning application. It presents Operating
System course topics, theory pages, and interactive practical algorithm
simulations in a cream-and-brown interface.

## Features

### Course topics
- Operating System
- Process Management
- Process Control Block (PCB)
- CPU Scheduling
- Process Synchronization
- Deadlock
- Memory Management
- Virtual Memory
- Page Replacement
- Disk Scheduling
- File System

### Interactive simulators

| Topic | Implemented algorithms / demonstrations |
|---|---|
| CPU Scheduling | FCFS, non-preemptive SJF, preemptive SRTF, non-preemptive Priority, Round Robin |
| Disk Scheduling | FCFS, SSTF, SCAN, C-SCAN, LOOK, C-LOOK |
| Memory Management | First Fit, Best Fit, Worst Fit |
| Page Replacement / Virtual Memory | FIFO, LRU, Optimal |
| Process Synchronization | Bounded-buffer Producer-Consumer teaching simulation, counting semaphore trace |
| Deadlock | Banker's Algorithm safety check and safe sequence |

The simulator input fields accept values entered by the teacher/student. Results
are calculated from those values; the examples are only starting data.

### Theory
The dashboard retains the topic theory content from the supplied project.
Theory Markdown files are stored in `theory/` for further editing and expansion.

## Project structure

```text
NovaOS/
├── CMakeLists.txt
├── main.cpp
├── README.md
├── include/
│   ├── cpu_scheduling.h
│   ├── disk_scheduling.h
│   ├── synchronization.h
│   ├── memory_management.h
│   ├── page_replacement.h
│   └── bankers_algorithm.h
├── src/
│   ├── algorithms/
│   │   ├── cpu_scheduling.cpp
│   │   ├── disk_scheduling.cpp
│   │   ├── synchronization.cpp
│   │   ├── memory_management.cpp
│   │   ├── page_replacement.cpp
│   │   └── bankers_algorithm.cpp
│   └── ui/
│       ├── dashboard.cpp
│       ├── dashboard.h
│       ├── simulator_page.cpp
│       └── simulator_page.h
├── theory/
└── resources/
```

## Requirements

- Windows 10/11
- Qt 6 Widgets (tested target: Qt 6.12.1 MinGW 64-bit)
- MinGW-w64 C++ compiler
- CMake 3.16 or newer
- C++17 support

## Build in VS Code / PowerShell

Open the NovaOS project folder (the folder containing `CMakeLists.txt`) in VS
Code. Open a terminal in that folder and run:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --parallel
```

Run the application:

```powershell
.\build\NovaOS.exe
```

If CMake cannot find Qt, confirm that `Qt6_DIR` in `CMakeLists.txt` points to
your Qt installation's `lib/cmake/Qt6` folder. For the installation used while
developing this project, it is:

```text
C:/Qt/6.12.1/mingw_64/lib/cmake/Qt6
```

If an old build directory causes a configuration problem, close the app and
delete the `build` folder, then run the two build commands again.

## How to use the simulators

1. Open a topic from the dashboard or left sidebar.
2. Select **Practical Simulator**.
3. Select an algorithm.
4. Click **Load Example** to see the required input format.
5. Edit the values as required.
6. Click **Run Simulation**.
7. Read the calculated results in the output panel.

### Input formats

#### CPU Scheduling
One process per line:

```text
ProcessID,ArrivalTime,BurstTime,Priority
P1,0,5,2
P2,1,3,1
P3,2,1,3
```

Priority uses the convention **smaller number = higher priority**.
Round Robin takes a positive time quantum in Extra options.

Output includes a Gantt execution sequence, CT, TAT, WT, average WT and
average TAT. Formulas:
- Turnaround Time = Completion Time - Arrival Time
- Waiting Time = Turnaround Time - Burst Time

#### Disk Scheduling
Input data is a comma-separated request queue:

```text
98,183,37,122,14,124,65,67
```

Extra options:

```text
initialHead,diskSize,direction
53,200,R
```

Use `R` for right and `L` for left. Cylinders are numbered from `0` to
`diskSize - 1`. SCAN and C-SCAN include travel to the disk edge(s); LOOK and
C-LOOK stop at request limits.

#### Memory Management
- Input data: comma-separated memory block sizes.
- Extra options: comma-separated process sizes.

Example:
- Blocks: `100,500,200,300,600`
- Processes: `212,417,112,426`

#### Page Replacement
- Input data: comma-separated page reference string.
- Extra options: positive number of frames.

Example:
- References: `7,0,1,2,0,3,0,4,2,3,0,3,2`
- Frames: `3`

#### Process Synchronization
Producer-Consumer:
- Input data: comma-separated items.
- Extra options: buffer capacity.

Semaphore:
- Input data: comma-separated `wait` and `signal` operations.
- Extra options: initial semaphore count.

These are deterministic educational traces, not actual concurrent operating
system threads.

#### Banker's Algorithm
Enter three sections separated by `|`:
1. Allocation matrix rows separated by semicolons.
2. Maximum-demand matrix rows separated by semicolons.
3. Available vector.

Example:

```text
0,1,0;2,0,0;3,0,2;2,1,1;0,0,2 | 7,5,3;3,2,2;9,0,2;2,2,2;4,3,3 | 3,3,2
```

The result displays the Need matrix, safe/unsafe status, and safe sequence.
Process indexes in the algorithm result are zero-based; the UI labels them
starting at P0.

## Notes and academic limitations

- The algorithm implementations are intended for learning and demonstration.
- SJF and Priority are implemented as non-preemptive variants; SRTF is
  preemptive.
- Priority convention is lower numeric value means higher priority.
- The Producer-Consumer screen uses a deterministic teaching trace to show
  bounded-buffer events. It does not create real OS threads or mutexes.
- Semaphore screen displays a sequential counting-semaphore trace.
- The current practical UI uses text-based input formats for compactness and
  reliability. It can be expanded later into row-based forms and graphical
  Gantt/frame visualizations.
- Process Management, PCB, Operating System, and File System retain their
  theory pages. Dedicated interactive state/PCB/file-system visual widgets
  are future enhancements, not claimed as implemented in this build.

## Code organization

- `include/`: public data structures and algorithm declarations.
- `src/algorithms/`: commented C++ algorithm logic and calculations.
- `src/ui/`: Qt dashboard and simulator screens.
- `theory/`: course theory notes.
- `resources/`: Qt resources and visual styling assets.


## Verification status

The six algorithm translation units were compiled with a C++17 compiler using
`-Wall -Wextra -pedantic`, and a small automated smoke test exercised CPU
scheduling, disk scheduling, memory allocation, page replacement,
synchronization, and Banker's Algorithm.

The Qt Widgets application itself must be built on the target Windows machine
with the Qt 6.12.1 MinGW kit configured in this project's CMake file. This
runtime environment does not have the Qt SDK installed, so a full Windows GUI
build could not be performed here.


## Practical simulator page fix (December 2026)

The practical-page navigation has been corrected so NovaOS creates the simulator
inside its navigation container before inserting that container into the
QStackedWidget. This avoids the previous add/remove/re-parent sequence that
could leave the practical page blank.

The algorithm selector now reloads the matching sample input/options whenever
you change algorithms.

### Rebuild on Windows (Qt 6 + MinGW)

From the NovaOS project folder, open a terminal and run:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

Then launch the generated `NovaOS.exe` from the build folder (or use your
existing VS Code CMake launch configuration).

### Open a practical simulator

1. Open a topic that has an interactive algorithm (CPU Scheduling, Disk
   Scheduling, Memory Management, Virtual Memory, Page Replacement,
   Process Synchronization, or Deadlock).
2. Click **Practical Simulator**.
3. Choose an algorithm, use the loaded sample data, and click **Run Simulation**.
4. Use **Back to Topic** to return.

### Input formats

- CPU Scheduling: one process per line: `ID,Arrival,Burst,Priority`.
  Priority is optional; smaller number means higher priority. Round Robin
  uses the Extra options field for its time quantum.
- Disk Scheduling: comma-separated requests. Extra options:
  `initialHead,diskSize,R-or-L`.
- Memory Management: comma-separated memory block sizes. Extra options:
  comma-separated process sizes.
- Page Replacement / Virtual Memory: comma-separated page reference string.
  Extra options: frame count.
- Process Synchronization: Producer-Consumer uses comma-separated items and
  buffer capacity in Extra options. Semaphore uses comma-separated `wait`
  and `signal` operations.
- Deadlock: enter Allocation rows, Maximum rows, and Available vector in the
  format shown by the Load Example button.

Note: this update fixes the blank practical-page navigation and improves
sample-data switching. It does not add animated execution timelines or
graphical Gantt bars; current results are displayed in the simulator output.
