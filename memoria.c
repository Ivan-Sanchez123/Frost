#include "memoria.h"

#include <stdio.h>
#include <string.h>

#include <stdlib.h>

#include "lexer.h"

#include "config.h"


Variable tabla_simbolos[100];
int contador_variables = 0;


// Guarda una variable nueva con la informacion que se le pase
void guardar_variable(char* nombre_nuevo, Valor valor_nuevo){

    // Si lo que hay que guardar es un texto, se le hace hueco en la ram y se guarda la direccion de memoria de la palabra en el contenido de la variable
    if(valor_nuevo.tipo == TIPO_TEXTO){
        char* copia = malloc(strlen(valor_nuevo.dato.texto) + 1);
        strcpy(copia, valor_nuevo.dato.texto);
        valor_nuevo.dato.texto = copia;
    }

    // Bucle para guardar la variable en tabla_simbolos
    for(int i = 0; i < contador_variables; i++){
        if(strcmp(tabla_simbolos[i].nombre, nombre_nuevo) == 0){
            // Mirar si lo que habia guardado en la RAM era un texto, en ese caso, libera el espacio por si hay un cambio de tipo o longitud
            if (tabla_simbolos[i].contenido.tipo == TIPO_TEXTO){
                free(tabla_simbolos[i].contenido.dato.texto);
            }

            // Guardar el dato nuevo en el sitio limpio
            tabla_simbolos[i].contenido = valor_nuevo;
            return;
        }
    }
    // Ver si las variables superan el limite permitido
    if(contador_variables < 100){
        strncpy(tabla_simbolos[contador_variables].nombre, nombre_nuevo, 49);
        tabla_simbolos[contador_variables].nombre[49] = '\0';
        tabla_simbolos[contador_variables].contenido = valor_nuevo;
        contador_variables++;
    }else{
        printf("ERROR: No hay sitio en la memoria para tantas variables. \n");
    }
}




// Busca variable por nombre y devuelve el valor si la encuentra
Valor buscar_variable(char* nombre_buscado){
    for(int i = 0; i < contador_variables; i++){
        if(strcmp(tabla_simbolos[i].nombre, nombre_buscado) == 0){
            if(MODO_DEBUG == 1) printf("Variable encontrada en la memoria.\n");
            return tabla_simbolos[i].contenido;
        }
    }
    printf("ERROR: Variable no encontrada en la memoria. SOLUCION: Asegurate de crear la variable antes de llamarla. Linea: %d.\n", token_actual.linea);
    Valor nulo;
    nulo.tipo = TIPO_NULO;
    return nulo;
}