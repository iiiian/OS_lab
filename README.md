# Embedded OS Algorithm Labs


## Overview

C++ exercises that implement core operating-system mechanisms. Demonstrating working knowledge of linker, cpu schedulers, memory pager, and disk I/O scheduler.

## Repository Layout

| Path   | Brief | Description |
|--------|--------------------|--------------------|
| `lab1` | Two-Pass Linker | Two-pass linker with streaming tokenizer implementing line/column tracking, symbol table validation, relocation pass with detailed warnings. |
| `lab2` | CPU Scheduling Simulator | Event-driven CPU scheduler that supports FCFS, LCFS, SRTF, Round Robin, Priority, and Preemptive Priority policies plus utilization statistics. |
| `lab3` | Paging Simulator | Page scheduling using FIFO, Random, Clock, NRU, Aging, and Working-Set page replacement, along with per-process accounting. |
| `lab4` | Disk I/O Scheduler | Disk IO scheduler implementing FIFO, SSTF, LOOK, CLOOK, and FLOOK disk head strategies driven by trace files. |

## Implementation Notes
- **Composition over Inheritance:** Use pure virtual interface class and polymorphism to ensure code reuse and modular design.
- **Deterministic traces:** All simulations consume plain-text trace files and produce reproducible text output, making it easy to compare algorithm behavior.

## Build & Run
The commands below assume you are in the repository root.

### Lab 1 – Two-Pass Linker
```bash
cd lab1
make            # builds build/main with clang++ -std=c++20 by default
./build/main path/to/input.txt
```
Output shows the symbol table, memory map, and any warnings for unused or multiply defined symbols.

### Lab 2 – CPU Scheduling Simulator
```bash
cd lab2
make release    # or `make debug` for assertions and warnings
./build/main -sR5 input.txt rand.txt
```
`-s` selects the scheduler (examples: `F` for FCFS, `L` for LCFS, `S` for SRTF, `R5` for Round Robin with quantum 5, `P10:2` for Priority with quantum 10/max priority 2, `E10:4` for Preemptive Priority). Use `-lN` to raise the log level (0–3). Summary statistics include CPU/IO utilization, turnaround, wait times, and throughput.

### Lab 3 – Demand Paging Simulator
```bash
cd lab3
make release
./build/main -f 32 -a a -o PS input.txt rand.txt
```
Flags:
- `-f <frames>`: frame count.
- `-a <algo>`: `f` FIFO, `r` Random, `c` Clock, `e` NRU, `a` Aging, `w` Working Set.
- `-o <OPS>`: toggles detail (e.g., `P` prints all page tables, `F` prints the frame table, `S` prints per-process statistics).

The simulator prints each instruction, page-fault handling steps, final tables (if requested), and total cost.

### Lab 4 – Disk I/O Scheduler
```bash
cd lab4
make release
./build/main -sS input.txt
```
`-s` chooses the algorithm: `N` FIFO, `S` SSTF, `L` LOOK, `C` CLOOK, `F` FLOOK. The program logs per-request timing information followed by the aggregate summary line.
