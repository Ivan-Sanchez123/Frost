#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "lexer.h"
#include "parser.h"

// Funcion para leer el archivo
char* leer_archivo(const char* ruta){
    FILE* archivo = fopen(ruta, "rb");
    if(archivo == NULL){
        printf(
            "ERROR: No se pudo abrir el archivo '%s'. SOLUCION: Asegurate de que "
            "has escrito bien el nombre o el archivo existe en la misma carpeta.\n", ruta
        );
        exit(1);
    }

    // Ir al final para saber cuantos bytes mide el archivo
    fseek(archivo, 0, SEEK_END);
    long tamano = ftell(archivo);
    rewind(archivo); // Volvemos al principio

    // Pedir la memoria exacta y leer todo
    char* contenido = malloc(tamano + 1);
    fread(contenido, 1, tamano, archivo);
    contenido[tamano] = '\0';

    fclose(archivo);
    return contenido;
}




int main(int argc, char* argv[]) {
    // Si pasas un archivo por la terminal, usa ese; si le das al play, abre "prueba.frst"
    const char* ruta_archivo = (argc >= 2) ? argv[1] : "prueba.frst";

    char* codigo = leer_archivo(ruta_archivo);

    inicializar_analizador(codigo);
    token_actual = llamar_funciones();
    parsear();

    free(codigo); // Liberar memoria que ocupaba el codigo
    printf("\n--- Frost ha terminado de leer '%s' con exito ---\n", ruta_archivo);

    return 0;
}