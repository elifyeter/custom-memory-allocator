# Custom Memory Allocator and Benchmark Suite

## Overview

This project implements a custom dynamic memory allocator in C for x86-64 Linux systems.

The allocator supports:

- Custom malloc
- Custom free
- Custom realloc
- Block splitting
- Immediate coalescing
- 8-byte alignment
- Heap metadata management
- Benchmark comparison against glibc malloc

The project was developed for the Computer Architecture course.

---

# Project Structure

```text
.
├── my_malloc.c
├── my_malloc.h
├── test.c
├── benchmark.c
├── Makefile
└── README.md
```

---

# Features

## Block Metadata

Each heap block contains:

- Header
- Payload
- Footer

The allocator tracks:

- block size
- allocation status
- neighboring blocks

---

## Splitting

Large free blocks are split into:

- allocated portion
- remaining free block

This improves memory utilization.

---

## Coalescing

Adjacent free blocks are merged during free operations.

This reduces external fragmentation.

---

## Realloc Support

The allocator supports dynamic resizing of memory blocks.

---

# Build Instructions

## Compile

```bash
make
```

## Run tests

```bash
./test
```

or

```bash
make run
```

## Run benchmark

```bash
./benchmark
```

or

```bash
make bench
```

---

# Valgrind Verification

```bash
make valgrind
```

---

# Benchmark Metrics

The benchmark measures:

- Runtime
- Throughput (ops/s)
- Latency (us/op)
- Heap size
- Peak payload
- Memory utilization

---

# Environment

- Language: C
- Platform: x86-64 Linux
- Compiler: GCC
- Tools:
  - GDB
  - Valgrind

---

# Authors

- Elif Yeter
- Zeynep Sena Pehlivan