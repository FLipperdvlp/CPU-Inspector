<div align="center">

# ⚡ CPU Inspector

### Explore what's happening beneath the code.

**A low-level playground built with C++ and x86-64 Assembly.**

[![C++20](https://img.shields.io/badge/C++-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![NASM](https://img.shields.io/badge/Assembly-NASM-525252?style=for-the-badge)](https://www.nasm.us/)
[![Platform](https://img.shields.io/badge/Platform-Windows-0078D4?style=for-the-badge&logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![Status](https://img.shields.io/badge/Status-In%20Development-orange?style=for-the-badge)](#-roadmap)

<br>

**CPU Inspector** is an experimental desktop application designed to make low-level computer operations easier to explore, understand, and experiment with.

</div>

---

## 🧠 What is CPU Inspector?

Have you ever wondered what actually happens when you set a single bit, manipulate a register, or store a number in memory?

CPU Inspector is a project built to explore these concepts through an interactive interface.

Instead of just reading about computer architecture, you can experiment with it.

The application combines **C++ for application logic** and **x86-64 Assembly for low-level operations**.

---

## ✨ Features

| Feature | Description | Status |
|:---|:---|:---:|
| 🔢 Bit Operations | Set, clear, toggle and test individual bits | 🟢 |
| 🖥️ Register Explorer | Explore register-related concepts | 🟡 |
| 💾 Memory Explorer | Visualize memory representation | 🟡 |
| ⚡ Benchmarks | Compare C++ and Assembly implementations | 🟡 |
| 🎨 Interactive GUI | Desktop interface powered by Dear ImGui | 🟢 |

🟢 Implemented &nbsp; 🟡 Planned / In Development

---

## 🔬 Bit Operations Playground

One of the main features is an interactive bit manipulation playground.

You can experiment with four fundamental operations:

| Operation | Assembly instruction | Description |
|:---|:---:|:---|
| SET | `BTS` | Set a bit to 1 |
| CLEAR | `BTR` | Set a bit to 0 |
| TOGGLE | `BTC` | Invert a bit |
| TEST | `BT` | Check the value of a bit |

### Example

Let's say we have:

```text
Decimal:  10
Binary:   00001010
Hex:      0x0A
```

We want to set bit number 2:

```text
Before:   00001010
                 ↑
After:    00001110
```

Result:

```text
Decimal:  14
Hex:      0x0E
```

<details>
<summary>⚙️ How does it work internally?</summary>

The application calls an Assembly function from C++.

For example:

```cpp
extern "C" {
    std::uint64_t asm_set_bit(
        std::uint64_t value,
        std::uint64_t index
    );
}
```

The actual operation is performed using NASM:

```asm
asm_set_bit:
    bts rcx, rdx
    mov rax, rcx
    ret
```

This demonstrates how C++ and Assembly can work together in one application.

</details>

---

## 🏗️ Architecture

The project follows a simple separation of responsibilities:

```text
CPU-Inspector/
│
├── external/
│   └── imgui/             # Dear ImGui library
│
├── include/               # Application headers
│
├── src/
│   ├── ui/
│   │   └── main.cpp       # Application entry point and GUI
│   │
│   └── asm/
│       └── bit_operations.asm
│
├── build/                  # Compiled files
│
└── README.md
```

### Technology Stack

| Technology | Purpose |
|:---|:---|
| C++20 | Application logic |
| NASM | x86-64 Assembly |
| Dear ImGui | Graphical interface |
| GLFW | Window management |
| OpenGL | Rendering |
| GCC (UCRT64) | C++ compiler |

---

## 🚀 Getting Started

### 1. Requirements

Before building the project, make sure you have:

- Windows 10/11 x64
- MSYS2 UCRT64
- GCC
- NASM
- GLFW
- Git

### 2. Install dependencies

Open the **MSYS2 UCRT64** terminal:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc \
mingw-w64-ucrt-x86_64-glfw git
```

### 3. Clone the repository

```bash
git clone https://github.com/YOUR_USERNAME/CPU-Inspector.git
cd CPU-Inspector
```

### 4. Download Dear ImGui

```bash
git clone https://github.com/ocornut/imgui.git external/imgui
```

### 5. Compile Assembly

```bash
nasm -f win64 src/asm/bit_operations.asm -o build/bit_operations.o
```

### 6. Compile the application

```bash
g++ -std=c++20 -O2 -Iexternal/imgui -Iexternal/imgui/backends 
src/ui/main.cpp 
src/ui/bit_operations_view.cpp 
src/ui/dashboard.cpp 
src/ui/register_view.cpp 
src/ui/login_view.cpp 
external/imgui/imgui.cpp 
external/imgui/imgui_draw.cpp 
external/imgui/imgui_tables.cpp 
external/imgui/imgui_widgets.cpp 
external/imgui/backends/imgui_impl_glfw.cpp 
external/imgui/backends/imgui_impl_opengl3.cpp 
build/bit_operations.o -o 
build/CPU-Inspector.exe -lglfw3 -lopengl32 -lgdi32
```

### 7. Run

```bash
./build/CPU-Inspector.exe
```

---

## 🗺️ Roadmap

The project is being developed step by step.

- [x] Set up C++20 development environment
- [x] Integrate NASM with C++
- [x] Create initial GUI
- [x] Implement basic bit operations
- [ ] Build register visualization
- [ ] Implement memory explorer
- [ ] Add C++ vs Assembly benchmarks
- [ ] Add more Assembly instructions
- [ ] Improve application architecture
- [ ] Add configuration and settings

---

## 🎯 Project Goals

This project is also a learning experience.

The main goals are:

- Understand how processors manipulate data.
- Learn x86-64 Assembly in practice.
- Explore communication between C++ and Assembly.
- Understand registers, bits, and memory.
- Experiment with performance differences between implementations.

---

## 🤝 Contributing

This is currently a personal experimental project, but suggestions, ideas, and constructive feedback are welcome.

If you find a bug or have an idea for a new feature, feel free to open an issue.

---

<div align="center">

### Built to understand what happens under the hood.

**CPU Inspector** · C++20 · NASM · x86-64

</div>
