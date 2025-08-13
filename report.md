# Memory Management Project Report

## Introduction
This report documents the implementation and analysis of memory management using `mmap()` and `munmap()` system calls in Linux. The project demonstrates how memory allocation works at the system level and how it affects the process's memory image.

## Implementation Details

### mmap_demo.c
This program demonstrates:
1. Initial memory usage
2. Memory allocation using `mmap()`
3. Writing to the allocated memory
4. Memory deallocation using `munmap()`

### analyse.sh
A shell script that:
1. Takes a process ID as input
2. Monitors the process's memory usage
3. Displays memory mappings from `/proc/<PID>/maps`

## Observations and Analysis

### Memory Usage at Different Stages

| Stage | Virtual Memory (VSZ) | Resident Set Size (RSS) |
|-------|----------------------|-------------------------|
| Initial State | | |
| After mmap | | |
| After Writing | | |
| After munmap | | |

### Memory Mappings Analysis

#### Before mmap()
```
[Initial memory mappings will be shown here]
```

#### After mmap()
```
[Memory mappings after mmap will be shown here]
```

#### After Writing to Memory
```
[Memory mappings after writing will be shown here]
```

## Discussion of Key Concepts

### Lazy Allocation
[Explain how Linux uses lazy allocation for memory pages]

### Page Faults
[Describe when and why page faults occur in this context]

### Virtual vs Physical Memory
[Explain the difference between VSZ and RSS and what they represent]

## Conclusion
[Summarize your findings and what you learned from this project]

## References
- `man mmap`
- `man proc`
- Linux Kernel Documentation
