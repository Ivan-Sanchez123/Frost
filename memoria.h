#ifndef MEMORIA_H
#define MEMORIA_H

// Definir tipos de variable
typedef enum{
  TIPO_NUMERO,
  TIPO_TEXTO,
  TIPO_BOOLEANO,
  TIPO_NULO
} TipoDato;

// Definir los tipos de valor que puede tener una variable
typedef struct{
  TipoDato tipo;
  union{
    double numero;
    char* texto; //Puntero dinamico para que el texto no tenga limite de longitud
    int booleano;
  } dato;
} Valor;

// Definir la variable con nombre y contenido previamente definido
typedef struct {
  char nombre[50];
  Valor contenido;
} Variable;

// Definir espacio de la RAM donde estan las variables
extern Variable tabla_simbolos[100];

// Definir maximo numero de variables
extern int contador_variables;

void guardar_variable(char* nombre_nuevo, Valor valor_nuevo);
Valor buscar_variable(char* nombre_buscado);

#endif