#ifndef MEMORIA_H
#define MEMORIA_H

typedef struct {
  char nombre[50];
  double valor;
} Variable;

extern Variable tabla_simbolos[100];
extern int contador_variables;

void guardar_variable(char* nombre_nuevo, double valor_nuevo);
double buscar_variable(char* nombre_buscado);

#endif