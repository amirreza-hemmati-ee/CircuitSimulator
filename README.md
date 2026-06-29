# Transient MNA Circuit Simulator

[📄 Download Technical Documentation (PDF)](./mna_simulator_documentation.pdf)
A high-performance, command-line transient circuit simulator written in C++17. This engine utilizes **Modified Nodal Analysis (MNA)** coupled with the **Backward Euler (Implicit)** numerical integration method to solve dynamic, stiff RLC circuits and networks containing dependent sources with maximum numerical stability.

## Features

- **Linear Components:** Resistors ($R$), Capacitors ($C$), Inductors ($L$).
- **Independent Sources:** DC Voltage Sources ($V$), DC Current Sources ($I$).
- **Dependent Sources:** 
  - **VCVS** (Voltage-Controlled Voltage Source / `E` element)
  - **VCCS** (Voltage-Controlled Current Source / `G` element)
- **Numerical Engine:** Backward Euler integration scheme preventing artificial oscillations in stiff inductive/capacitive loops.
- **Architecture:** Memory-optimized object architecture preventing redundant re-allocations or string slicing during time-stepping.
- **Solver:** Built-in Gaussian Elimination solver with partial pivoting for singular-matrix mitigation.

## Matrix Formulation

The engine constructs the augmented nodal matrix equation at each time step $n$:

$$A \cdot x_n = B(x_{n-1})$$

Where $A$ contains static conductances and discrete companion models ($G_{eq}$), $x_n$ represents the unknown node voltages and independent/dependent branch currents, and $B$ stores independent source values alongside history current/voltage terms ($I_{eq}$) from past states.

## Getting Started

### Prerequisites
A compiler supporting **C++17** or higher (e.g., `g++` 9+, `clang`, or MSVC).

### Compilation
Compile all source files using your terminal:
```bash
g++ -std=c++17 -O3 -Wall -o mna_sim main.cpp Component.cpp Circuit.cpp Solver.cpp
