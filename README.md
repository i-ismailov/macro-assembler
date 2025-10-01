# Macro & Assembler (ANSI C90)

This project implements a **two-pass macro processor and assembler** written in ANSI C90.
It was developed as part of a university systems programming assignment and demonstrates low-level programming concepts such as symbol tables, macro expansion, parsing, and code generation.

---

## 📂 Project Structure

```
macro-assembler/
│
├── src/                 # C source code
│   ├── assembler.c/h    # Core assembler (two-pass)
│   ├── macro.c/h        # Macro processor
│   ├── symbol.c/h       # Symbol table implementation
│   ├── common.c/h       # Shared utilities
│   └── main.c           # Entry point
│
├── examples/inputs/     # Input assembly files (.as)
│   ├── test_ps.as
│   ├── test2_ps.as
│   └── hello.as
│
├── examples/expected/   # (Optional) expected outputs for testing
│
├── build/               # Compiled objects and final binary (ignored by git)
│
├── Makefile             # Build automation
├── .gitignore           # Git ignore rules
├── LICENSE              # Project license (MIT by default)
└── README.md            # This file
```

---

## ⚙️ Requirements

* **GCC** (tested with MinGW GCC 6.3.0 on Windows, but any ANSI C90-compatible compiler works).
* **GNU Make** (on Windows use `mingw32-make`).

---

## 🛠️ Build Instructions

### On Linux / macOS

```bash
make
```

### On Windows (PowerShell / CMD)

```powershell
mingw32-make
```

This will compile all sources into `build/assembler.exe`.

---

## ▶️ Run

To run the assembler with an input file:

```bash
# Linux/macOS
make run ARGS="examples/inputs/test_ps.as"

# Windows
mingw32-make run ARGS="examples\inputs\test_ps.as"
```

---

## 📄 Input & Output

1. Input files must have the extension `.as`.
   Example:

   ```asm
   ; Sample assembly input
   MAIN:   mov r3, LENGTH
           add r2, r3
           stop
   LENGTH: .data 6
   ```

2. After processing, the following files are generated (next to the input file):

   * `file.as.mcr` → after macro expansion
   * `file.as.ob`  → object code
   * `file.as.ent` → entries table
   * `file.as.ext` → externals table

---

## 🧹 Clean

To remove build artifacts:

```bash
# Linux/macOS
make clean

# Windows
mingw32-make clean
```

---

## 📜 License

This project is distributed under the MIT License.
See the [LICENSE](LICENSE) file for details.
