# ❄️ FROST (FROm Scratch to Text)

**FROST** is a Spanish-based programming language designed to bridge the gap between visual block programming (like Scratch) and real-world, low-level text programming.

It is built on the principle of **progressive disclosure**: a child can start writing code with zero friction and human-readable errors, while advanced users can scale up to custom bit-width integers and direct memory pointers within the exact same language.

---

## ✨ Core Philosophy

* **Zero-Friction Entry:** Clean, Spanish syntax without semicolons (`;`), noisy brackets, or intimidating boilerplate.
* **Guided Error Messages:** Instead of cryptic compiler crashes, FROST points out the exact line and provides a clear `"SOLUCION:"` (Solution) in plain Spanish.
* **Infinite Integers by Default:** Beginners never have to worry about integer overflows (`int` limits).
* **Scalable Low-Level Control:** Advanced programmers can explicitly optimize memory using custom bit-sized integers (e.g., `u7`, `u24`, `i128`) and raw pointers.

---

## 🚀 Current Syntax Example

```text
crear f = 10
f = 25
imprimir f
imprimir "Hola Frost"
```

---

## 🏗️ Project Architecture

Written from scratch in pure **C**, modularized into four core components:

* `lexer.h / lexer.c` — Lexical analyzer (tokenizer) with line tracking and literal detection.
* `memoria.h / memoria.c` — Symbol table and memory management for variables.
* `parser.h / parser.c` — Syntax validation, instruction execution, and guided error reporting.
* `main.c` — Entry point and interpreter runner.

---

## 🛠️ How to Compile & Run

Using `gcc`:

```bash
gcc main.c lexer.c memoria.c parser.c -o frost
./frost
```

---

## 🗺️ Roadmap

- [x] Modular C architecture (`lexer`, `memoria`, `parser`, `main`)
- [x] Variable creation, reassignment, and printing
- [x] Beginner-friendly error messages with solutions
- [x] String storage inside variables
- [x] Arithmetic expression evaluator (`+`, `-`, `*`, `/`, parentheses)
- [x] Functions for knowing the type of a variable
- [x] Reading inputs from the user
- [x] Conditionals and loops
- [ ] Arbitrary-precision integers (`BigInt`) by default
- [ ] Custom bit-width integer types and memory pointers
- [ ] Control flow (`si / sino`, `mientras`, `repetir`) and functions
