#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "memoria.h"

// Comprueba si el token de argumento coincide
void consumir(TipoToken token, const char* mensaje_error) {
  if (token_actual.tipo == token) {
    token_actual = llamar_funciones();
  } else {
    printf("%s", mensaje_error);
    printf(" Linea: %d.\n", token_actual.linea);
    exit(1);
  }
}

// Extrae el texto limpio del token y le añade el caracter nulo para usarlo como cadena normal
void obtener_id(Token t, char* destino) {
  strncpy(destino, t.inicio, t.longitud);
  destino[t.longitud] = '\0';
}

// Recibe 2 numeros en formato texto y un operador, los pasa a numero y devuelve el resultado de la operacion
double detectar_operacion(char* primero, Token operador, char* segundo) {
  if (operador.tipo == TOKEN_SUMA) {
    return atof(primero) + atof(segundo);
  }
  if (operador.tipo == TOKEN_RESTA) {
    return atof(primero) - atof(segundo);
  }
  if (operador.tipo == TOKEN_MULTIPLICACION) {
    return atof(primero) * atof(segundo);
  }
  if (operador.tipo == TOKEN_DIVISION) {
    return atof(primero) / atof(segundo);
  }
  printf(
      "ERROR: Operador no reconocido. SOLUCION: Cambia el operador por +, -, "
      "*, o /. Linea: %d.\n",
      token_actual.linea);
  return 0;
}

// Verifica la estructura crear -> nombre -> = -> valor
void validar_creacion() {
  consumir(TOKEN_CREAR,
           "ERROR: Comando 'crear' no identificado. SOLUCION: Pon la palabra "
           "'crear' antes del nombre de tu variable.");
  char nombre[50];
  obtener_id(token_actual, nombre);
  consumir(TOKEN_ID,
           "ERROR: Variable sin nombre. SOLUCION: Ponle un nombre a tu "
           "variable despues de 'crear' y antes de '='.");
  consumir(TOKEN_IGUAL,
           "ERROR: Signo '=' no reconocido. SOLUCION: Pon un signo '=' antes "
           "de darle valor a tu variable.");

  if (token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
      token_actual.tipo == TOKEN_ID) {
    double valor_num = 0;
    if (token_actual.tipo == TOKEN_ID) {
      char otro_nombre[50];
      obtener_id(token_actual, otro_nombre);
      valor_num = buscar_variable(otro_nombre);
    } else {
      char texto_num[50];
      obtener_id(token_actual, texto_num);
      valor_num = atof(texto_num);
    }
    token_actual = llamar_funciones();
    guardar_variable(nombre, valor_num);
  } else {
    printf(
        "ERROR: Tipo de dato no corresponde con el valor de una variable. "
        "SOLUCION: Pon un numero entero, un numero decimal o el nombre de "
        "otra variable. Linea: %d.\n",
        token_actual.linea);
    exit(1);
  }
}

// Verifica estructura imprimir -> variable
void validar_impresion() {
  consumir(TOKEN_IMPRIMIR,
           "ERROR: Comando 'imprimir' no identificado. SOLUCION: Pon la "
           "palabra 'imprimir' antes de la cosa que quieras imprimir.");

  if (token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL) {
    char texto_num[50];
    obtener_id(token_actual, texto_num);
    printf("%g\n", atof(texto_num));
    token_actual = llamar_funciones();
  } else if (token_actual.tipo == TOKEN_TEXTO) {
    printf("%.*s\n", token_actual.longitud, token_actual.inicio);
    token_actual = llamar_funciones();
  } else if (token_actual.tipo == TOKEN_ID) {
    char nombre[50];
    obtener_id(token_actual, nombre);
    double val = buscar_variable(nombre);
    printf("%g\n", val);
    token_actual = llamar_funciones();
  } else {
    printf(
        "ERROR: No es posible imprimir el tipo de dato introducido. SOLUCION: "
        "Pon un numero entero, un numero decimal, un texto entre comillas "
        "dobles (\") o el nombre de otra variable. Linea: %d.\n",
        token_actual.linea);
    exit(1);
  }
}

// Verifica estructura variable -> = -> valor / variable
void validar_reasignacion() {
  char nombre[50];
  obtener_id(token_actual, nombre);
  buscar_variable(nombre);  // Comprueba que exista
  consumir(TOKEN_ID,
           "ERROR: Nombre de variable no esta. SOLUCION: pon el nombre de "
           "variable antes del '='.");
  consumir(TOKEN_IGUAL,
           "ERROR: No hay signo '=' despues del nombre de la variable. "
           "SOLUCION: Pon el signo '=' despues del nombre para cambiar la "
           "variable de valor.");

  if (token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
      token_actual.tipo == TOKEN_ID) {
    double nuevo_val = 0;
    if (token_actual.tipo == TOKEN_ID) {
      char otro_nombre[50];
      obtener_id(token_actual, otro_nombre);
      nuevo_val = buscar_variable(otro_nombre);
    } else {
      char texto_num[50];
      obtener_id(token_actual, texto_num);
      nuevo_val = atof(texto_num);
    }
    token_actual = llamar_funciones();
    guardar_variable(nombre, nuevo_val);
  }
}

void parsear() {
  while (token_actual.tipo != TOKEN_FIN_ARCHIVO) {
    if (token_actual.tipo == TOKEN_CREAR) {
      validar_creacion();
    } else if (token_actual.tipo == TOKEN_IMPRIMIR) {
      validar_impresion();
    } else if (token_actual.tipo == TOKEN_ID) {
      validar_reasignacion();
    } else {
      printf(
          "ERROR: Las funciones escritas no existen. SOLUCION: Prueba con "
          "palabras como 'crear' o 'imprimir'. Linea: %d.\n",
          token_actual.linea);
      exit(1);
    }
  }
}