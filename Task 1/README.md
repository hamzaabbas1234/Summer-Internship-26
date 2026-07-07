# Task 1

## Objective

Benchmark matrix multiplication using the BLIS library.

---

## Task Description

Use the BLIS library to perform matrix multiplication for different matrix sizes.

Measure execution time.

Run every experiment 100 times.

Store the results.

---

## System

CPU:
Intel Core i7-8650U

Architecture:
x86-64

Cores:
4

Threads:
8

---

## Matrix Sizes

- 2048
- 4096
- 6144
- 8192

---

## Implementation

1. Built BLIS from source.
2. Linked BLIS with a C program.
3. Generated random matrices.
4. Performed GEMM.
5. Measured execution time.
6. Saved results to CSV.

---

## Results

| Size | Avg Time | GFLOPS |
|------|----------|---------|
|2048|0.460181|37.33|
|4096|3.813671|36.04|
|6144|12.686352|36.56|
|8192|30.357129|36.22|

---

## Observations

- Execution time increases with matrix size.
- GFLOPS remains nearly constant.
- BLIS efficiently utilizes the processor.

---

## Outcome

Google Sheet Link:

https://docs.google.com/spreadsheets/d/1r2njxYwkxPNtMQL0iGu2F_hBdTP8C2Lb7JFdJs4bF3Y/edit?gid=1641755875#gid=1641755875

Successfully benchmarked BLIS matrix multiplication and generated execution-time and performance statistics.