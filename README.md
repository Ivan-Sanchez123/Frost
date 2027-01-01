# ❄️ FROST (FROm Scratch to Text)

[🇪🇸 Leer en Español](#-español) | [🇬🇧 Read in English](#-english)

---

## 🇪🇸 Español

**FROST** es un lenguaje de programación basado en español diseñado para cerrar la brecha entre la programación visual por bloques (como Scratch) y la programación textual de bajo nivel en el mundo real.

Está construido bajo el principio de **revelación progresiva** (*progressive disclosure*): un estudiante puede empezar a escribir código sin fricción y con errores comprensibles, mientras que los usuarios avanzados pueden escalar hasta enteros con ancho de bits personalizado y punteros directos a memoria dentro del mismo lenguaje.

### ✨ Filosofía Principal

* **Entrada sin fricción:** Sintaxis limpia en español, sin puntos y coma (`;`) ni estructuras intimidantes como funciones `main()`.
* **Mensajes de error guiados:** En lugar de fallos crípticos del compilador, FROST señala la línea exacta y ofrece una `"SOLUCION:"` clara en español:
  ```text
  ERROR: Falta abrir parentesis antes de la condicion. SOLUCION: Pon el signo '(' antes de poner tu condicion. Linea: 4.
  ```
* **Enteros infinitos por defecto *(Planificado)*:** Los principiantes nunca tienen que preocuparse por desbordamientos de enteros (límites de `int`).
* **Control escalable de bajo nivel *(Planificado)*:** Los programadores avanzados podrán optimizar la memoria explícitamente usando enteros de tamaño de bits personalizado (ej. `u7`, `u24`, `i128`) y punteros puros.

### 🚀 Ejemplo de Sintaxis Actual

FROST ya soporta variables, expresiones matemáticas, lectura de datos del usuario, condicionales (`si` / `sino`) y bucles (`mientras`):

```text
crear contador = 1
crear limite = 5

imprimir("--- Contando en FROST ---")

mientras (contador <= limite) {
    si (contador == 3) {
        imprimir("Mitad del camino")
    } sino {
        imprimir(contador)
    }
    contador = contador + 1
}

imprimir("Listo")
```

### 🏗️ Arquitectura del Proyecto

Escrito desde cero en **C** puro, modularizado en cuatro componentes principales:

* `lexer.h / lexer.c` — Analizador léxico (*tokenizer*) con seguimiento de líneas y detección de literales.
* `memoria.h / memoria.c` — Tabla de símbolos y gestión de memoria para las variables.
* `parser.h / parser.c` — Validación sintáctica, ejecución de instrucciones y reporte de errores guiados.
* `main.c` — Punto de entrada y ejecutor del intérprete.

### 🛠️ Cómo Compilar y Ejecutar

Compila con `gcc` y ejecuta el intérprete:

```bash
gcc main.c lexer.c memoria.c parser.c -o frost
./frost
```
*(En Windows, ejecuta `frost.exe`)*

### 📚 Ejemplos

La carpeta [`examples/`](examples/) contiene programas pequeños para probar variables, operaciones, condicionales, bucles, textos y lectura de datos.

### 🗺️ Hoja de Ruta (Roadmap)

- [x] Arquitectura modular en C (`lexer`, `memoria`, `parser`, `main`)
- [x] Creación, reasignación e impresión de variables (`crear`, `imprimir()`)
- [x] Mensajes de error amigables con soluciones (`ERROR` + `SOLUCION`)
- [x] Almacenamiento de cadenas de texto en variables
- [x] Evaluador de expresiones aritméticas (`+`, `-`, `*`, `/`, paréntesis)
- [x] Inspección del tipo de dato de una variable
- [x] Lectura de datos introducidos por el usuario
- [x] Condicionales (`si` / `sino`) y bucles `mientras`
- [x] Operadores lógicos (`y`, `o`, `no`)
- [ ] Funciones definidas por el usuario con parámetros y valores de retorno
- [ ] Bucles `repetir`
- [ ] Enteros de precisión arbitraria (`BigInt`) por defecto
- [ ] Tipos enteros con ancho de bits personalizado (`u7`, `u24`, `i128`) y punteros a memoria

### 💬 ¡Pruébalo y Comparte tu Opinión!

FROST está en desarrollo activo y cada comentario ayuda a dar forma al lenguaje. Si estás echando un vistazo al repositorio:

* 🧪 **Pruébalo tú mismo:** Clona el repositorio, compílalo con `gcc` y anímate a escribir tus propios programas pequeños.
* 🐛 **¿Encontraste un fallo o un mensaje de error confuso?** ¡Abre un **Issue** para reportarlo!
* 💡 **¿Tienes ideas o sugerencias sobre el diseño del lenguaje?** Comparte tu opinión, propuestas o comentarios generales en la pestaña de **Issues**; me encantará leer qué te parece.
* ⭐ **¿Te gusta el proyecto?** Dale una estrella al repositorio y **compártelo con tus amigos, compañeros de clase o profesores** a los que les pueda gustar programar en español.

---

## 🇬🇧 English

**FROST** is a Spanish-based programming language designed to bridge the gap between visual block programming (like Scratch) and real-world, low-level text programming.

It is built on the principle of **progressive disclosure**: a student can start writing code with zero friction and human-readable errors, while advanced users can scale up to custom bit-width integers and direct memory pointers within the exact same language.

### ✨ Core Philosophy

* **Zero-Friction Entry:** Clean, Spanish syntax without semicolons (`;`) or intimidating boilerplate like `main()` functions.
* **Guided Error Messages:** Instead of cryptic compiler crashes, FROST points out the exact line and provides a clear `"SOLUCION:"` (Solution) in plain Spanish:
  ```text
  ERROR: Falta abrir parentesis antes de la condicion. SOLUCION: Pon el signo '(' antes de poner tu condicion. Linea: 4.
  ```
* **Infinite Integers by Default *(Planned)*:** Beginners never have to worry about integer overflows (`int` limits).
* **Scalable Low-Level Control *(Planned)*:** Advanced programmers will be able to explicitly optimize memory using custom bit-sized integers (e.g., `u7`, `u24`, `i128`) and raw pointers.

### 🚀 Current Syntax Example

FROST already supports variables, math expressions, user input, conditionals (`si` / `sino`), and loops (`mientras`):

```text
crear contador = 1
crear limite = 5

imprimir("--- Contando en FROST ---")

mientras (contador <= limite) {
    si (contador == 3) {
        imprimir("Mitad del camino")
    } sino {
        imprimir(contador)
    }
    contador = contador + 1
}

imprimir("Listo")
```

### 🏗️ Project Architecture

Written from scratch in pure **C**, modularized into four core components:

* `lexer.h / lexer.c` — Lexical analyzer (tokenizer) with line tracking and literal detection.
* `memoria.h / memoria.c` — Symbol table and memory management for variables.
* `parser.h / parser.c` — Syntax validation, instruction execution, and guided error reporting.
* `main.c` — Entry point and interpreter runner.

### 🛠️ How to Compile & Run

Compile with `gcc` and run the interpreter:

```bash
gcc main.c lexer.c memoria.c parser.c -o frost
./frost
```
*(On Windows, run `frost.exe`)*

### 📚 Examples

The [`examples/`](examples/) directory contains small programs demonstrating variables, math, conditionals, loops, strings, and user input.

### 🗺️ Roadmap

- [x] Modular C architecture (`lexer`, `memoria`, `parser`, `main`)
- [x] Variable creation, reassignment, and printing (`crear`, `imprimir()`)
- [x] Beginner-friendly error messages with solutions (`ERROR` + `SOLUCION`)
- [x] String storage inside variables
- [x] Arithmetic expression evaluator (`+`, `-`, `*`, `/`, parentheses)
- [x] Variable type inspection
- [x] Reading inputs from the user
- [x] Conditionals (`si` / `sino`) and `mientras` loops
- [x] Logical operators (`y`, `o`, `no`)
- [ ] User-defined functions with parameters and return values
- [ ] `repetir` loops
- [ ] Arbitrary-precision integers (`BigInt`) by default
- [ ] Custom bit-width integer types (`u7`, `u24`, `i128`) and memory pointers

### 💬 Try It Out & Share Your Feedback!

FROST is under active development, and every piece of feedback helps shape the language. If you are checking out the repo:

* 🧪 **Test it yourself:** Clone the repository, compile it with `gcc`, and try writing your own small scripts.
* 🐛 **Found a bug or confusing error message?** Open an **Issue** to report it!
* 💡 **Have ideas or thoughts on the language design?** Feel free to share your feedback, suggestions, or general opinion in the **Issues** tab—I'd love to read what you think.
* ⭐ **Like the project?** Give it a star and **share it with your friends, classmates, or teachers** who might enjoy programming in Spanish!
