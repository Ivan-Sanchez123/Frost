#include "memoria.h"

#include <stdio.h>
#include <string.h>

#include "lexer.h"

Variable tabla_simbolos[100];
int contador_variables = 0;

void guardar_variable(char* nombre_nuevo, double valor_nuevo){
    for(int i = 0; i < contador_variables; i++){
        if(strcmp(tabla_simbolos[i].nombre, nombre_nuevo) == 0){
            tabla_simbolos[i].valor = valor_nuevo;
            return;
        }
    }
    if(contador_variables < 100){
        strcpy(tabla_simbolos[contador_variables].nombre, nombre_nuevo);
        tabla_simbolos[contador_variables].nombre[49] = '\0';
        tabla_simbolos[contador_variables].valor = valor_nuevo;
        contador_variables++;
    }else{
        printf("ERROR: No hay sitio en la memoria para tantas variables. \n");
    }
}

double buscar_variable(char* nombre_buscado){
    for(int i = 0; i < contador_variables; i++){
        if(strcmp(tabla_simbolos[i].nombre, nombre_buscado) == 0){
            printf("Variable encontrada en la memoria.\n");
            return tabla_simbolos[i].valor;
        }
    }
    printf("ERROR: Variable no encontrada en la memoria. SOLUCION: Asegurate de crear la variable antes de llamarla. Linea: %d.\n", token_actual.linea);
}