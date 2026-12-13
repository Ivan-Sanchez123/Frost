#include <stdio.h>

#include "lexer.h"
#include "parser.h"



int main() {
    // 1. El código de prueba que escribiría un niño
    const char* codigo_prueba = "crear f = 10 \n imprimir f";

    // 2. Preparamos el Lexer (la función que ya tenías)
    inicializar_analizador(codigo_prueba);

    // 3. El paso clave: Cargamos el PRIMER token en la mesa
    // Asegúrate de que 'token_actual' esté declarada como global arriba
    token_actual = llamar_funciones();

    // 4. Llamamos a la regla de Frost que quieras probar
    // Por ahora, intenta llamar a la que estamos diseñando
    parsear();

    printf("\n--- Frost ha terminado de leer con exito ---\n");

    return 0;
}