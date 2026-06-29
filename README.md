# Transient MNA Circuit Simulator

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

Running the Simulator
Launch the compiled binary:
./mna_sim
Element,Syntax,Example,Description
Resistor,R <name> <n+> <n-> <value>,R1 1 2 100,100 Ω resistor between nodes 1 and 2
Capacitor,C <name> <n+> <n-> <value>,C1 2 0 1e-6,1 μF capacitor between node 2 and ground
Inductor,L <name> <n+> <n-> <value>,L1 2 3 10m,10 mH inductor between nodes 2 and 3
Voltage Source,V <name> <n+> <n-> <value>,V1 1 0 5.0,5V independent source
Current Source,I <name> <n+> <n-> <value>,I1 0 3 2.0,2A independent source
VCVS (E),E <name> <n+> <n-> <nc+> <nc-> <gain>,E1 4 0 2 0 5.0,"Amplifies V(2,0) by 5x at node 4"
VCCS (G),G <name> <n+> <n-> <nc+> <nc-> <gm>,G1 3 0 1 0 0.1,"Injects current proportional to V(1,0)"
Simulation Command
To trigger the transient simulation, use the tran command followed by the stop time and time step:
tran <tstop> <dt>
Example: tran 2.0 0.5 Simulates the network from $t = 0$ to $t = 2.0\text{s}$ with a $0.5\text{s}$ step.
