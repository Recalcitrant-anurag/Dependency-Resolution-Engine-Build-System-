# Dependency Resolution Engine (Build System)

Small C++ program that reads task dependency pairs and prints a valid build
order using topological sorting (Kahn's algorithm). If there is a cycle,
the program detects it and prints a cycle trace.

Repository layout

- `src/` — source files: `graph.h`, `graph.cpp`, `main.cpp`
- `tasks.txt` — sample input file with `task dependency` pairs per line
- `CMakeLists.txt` — optional CMake build file

Build

Requires a C++17 compiler (g++ / clang++ / MSVC).

With g++:

```powershell
cd Dependency-Resolution-Engine-Build-System-
g++ -std=c++17 -O2 -I src src/main.cpp src/graph.cpp -o resolver.exe
```

Or with CMake:

```powershell
mkdir build
cd build
cmake ..
cmake --build .
```

Run

```powershell
./resolver.exe tasks.txt
```

Input format

Each non-empty, non-comment line should contain two tokens: `<task> <dependency>`
meaning `dependency` must be completed before `task`. Lines starting with `#`
are treated as comments and skipped.

Example `tasks.txt`:

```
# Sample
build_core build_utils
build_ui build_core
package build_ui
```

The program prints either a build order or a cycle trace when a circular
dependency exists.
# Dependency-Resolution-Engine-Build-System-