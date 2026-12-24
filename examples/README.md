# Ejemplos de FROST / FROST Examples

Cada archivo `.frst` se puede ejecutar indicando su ruta al intérprete:

```bash
gcc main.c lexer.c memoria.c parser.c -o frost
./frost examples/01_hola_mundo.frst
```

| Archivo | Qué muestra |
| --- | --- |
| `01_hola_mundo.frst` | Imprimir texto |
| `02_variables_y_operaciones.frst` | Variables, precedencia y reasignación |
| `03_condicionales.frst` | `si` / `sino` y comparaciones |
| `04_bucle_mientras.frst` | Repetición con `mientras` |
| `05_textos_y_tipos.frst` | Variables de texto y `tipo()` |
| `06_entrada.frst` | Lectura de texto introducido por el usuario |

Each `.frst` file can be run by passing its path to the interpreter:

```bash
./frost examples/01_hola_mundo.frst
```
