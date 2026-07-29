# Rubik's Cube Simulator & Solver

A type-safe, optimized 3x3 Rubik's Cube simulation engine build with modern C++. This project features a robust command-line interface (CLI) to interact with cube
## Features

*   **Manual Input**: Allows you to set the input state of the cube using proper validation metrics
*   **Case-Insensitive CLI Parsing**: Dynamically tokenizes and processes single moves or complex string sequences (e.g., `R U R' U'`).
*   **State Visualization**: Support for 3D flat arrays, isolated single-face viewers, and 2D open cross-maps.

---

## 🛠️ Installation & Setup

Ensure a modern C++ compiler supporting **C++17** or newer installed.

### 1. Clone the repository
```bash
git clone https://github.com/ManvendraSingh-007/Rubiks-Cube
cd Rubiks-Cube
```

### 2. Compile the project
```bash
# Using standard g++ compiler
g++ -std=c++17 src/main.cpp src/cube.cpp src/cubeCLI.cpp src/cubeIO.cpp -o rubiks && ./rubiks
```
or using cmake
```bash
mkdir build && cd build && cmake .. && cmake --build .
```

### 3. Run the interactive interface (if built with cmake)
```bash
./rubiks
```

---

##  Command-Line Interface (CLI) Guide

When inside interactive mode (`>>>`), you can pass standard face moves sequentially or call utility engine functions.

### 1. Cube Manipulations (Singular or Batch Chains)
Moves follow standard Rubik's Cube notation (Case-Insensitive). Suffix options include none (Clockwise), `'` (Counter-Clockwise), or `2` (Double Turn/180°).
*   `U`, `U'`, `U2` — Manipulate the **Up** (White) face.
*   `D`, `D'`, `D2` — Manipulate the **Down** (Yellow) face.
*   `F`, `F'`, `F2` — Manipulate the **Front** (Green) face.
*   `B`, `B'`, `B2` — Manipulate the **Back** (Blue) face.
*   `L`, `L'`, `L2` — Manipulate the **Left** (Orange) face.
*   `R`, `R'`, `R2` — Manipulate the **Right** (Red) face.

*Example execution string:* `>>> R U R' U' F' U F`

### 2. Specialized Display Commands
*   `dcf` — Render standard structural view.
*   `dcm` — Render flat 2D net layout Cross-Map.
*   `dca` — Render raw 3D array matrix structural dump.
*   `dfX` — Render isolated single face, where `X` is an integer index from `0` to `5` (e.g., `df2`).
*   `mode` / `toggle` — Switch display metrics between raw integers (`0`-`5`) and face character symbols (`W`, `Y`, `G`, `B`, `O`, `R`).

### 3. System Utilities
*   `reset` / `sc` — Re-initialize the internal array back to a fully solved target state.
*   `rc` — Populate the internal byte structure with a pseudo-randomized scramble configuration.
*   `history` / `his` — Output a structured visual track of all moves performed in the active session.
*   `clear` / `cls` — Flush the host operating system terminal window clean.
*   `exit` / `q` — Terminate the execution program safely.

---

##  Future Enhancements
*   [X] Create simulator
*   [ ] Implement a solver (Kociemba's algorithm approach) for generating optimal solution steps.
*   [ ] Add parsing loops to process standard external `.scr` scramble log files.
*   [ ] Build out a lightweight graphical frontend framework utilizing SFML or ncurses.
