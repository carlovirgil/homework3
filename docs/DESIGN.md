# Design Document

## Architecture
The simulator follows a modular design separating data structures, algorithms, and visualization.

### Core Structures
- **process_t**: Holds all PCB (Process Control Block) data including execution state (`remaining_time`, `started`) and metrics (`turnaround_time`, etc.).
- **timeline_t**: Stores a sequence of events to reconstruct the Gantt chart. This allows decoupling the scheduling logic from the rendering logic.

### Time Simulation
The simulation uses a discrete event loop or a tick-based loop depending on the algorithm.
- **Non-preemptive (FIFO, SJF):** Calculated mathematically by advancing `current_time` by `burst_time`.
- **Preemptive (RR, STCF, MLFQ):** Uses a tick-by-tick (or event-driven) approach to allow context switching mid-burst.

### Interface
A CLI (Command Line Interface) was chosen to ensure cross-platform compatibility without heavy dependencies like GTK. It uses standard ANSI output for formatting.