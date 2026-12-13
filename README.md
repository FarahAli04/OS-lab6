# Lab 6: CPU Scheduling Policies

Team: Farah Ali El-Said "9281", Yasmin Haytham Mahmoud "9324"

# Description

The lab simulates and visualizes 8 CPU scheduling policies:

1. FCFS
2. RR (Round Robin, takes a quantum (for example 2-4))
3. SPN
4. SRT
5. HRRN
6. FB-1 (Feedback, all queues q=1)
7. FB-2i (Feedback, queue i has q=2^i)
8. Aging (takes a quantum, e.g. 8-1)

Each policy builds a timeline (which process runs at each time unit),
and the trace chart or stats table is printed from that timeline.

# Files

- lab6.cpp : source code
- Makefile : build rules
- README.md : this file

# Compile

Requires g++ (C++11) and make.

Run the following in the terminal (replace `lab-directory` with `YOUR DIRECTORY`):
```bash
cd lab-directory
make
```

This produces the binary `lab6` in the same directory. 

# Run

(Replace input.txt with any input file in the format below):

```bash
./lab6 < input.txt
```
or
```bash
cat input.txt | ./lab6
```
## Input format

    trace | stats
    comma-separated policies, e.g. 1,2-4,3
    last instant of the simulation
    number of processes
    name,arrival,service      (policies 1-7)
    name,arrival,priority     (policy 8)

- trace: prints a chart, "*" = running, "." = waiting in the ready list
- stats: prints finish, turnaround, and normalized turnaround per
  process, plus the means

# Testing

The provided test cases (e.g. 01a-input.txt and 01a-output.txt) are
not included. To check a test, place its files in the same folder and run (No output from diff means the test passes):

```bash
cat 01a-input.txt | ./lab6 | diff 01a-output.txt -
```
