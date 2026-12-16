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
      token_actual.tipo == TOKEN_ID || token_actual.tipo == TOKEN_TEXTO) {
    Valor valor_num;

    // Si es del tipo  variable = variable
    if (token_actual.tipo == TOKEN_ID) {
      char otro_nombre[50];
      obtener_id(token_actual, otro_nombre);
      valor_num = buscar_variable(otro_nombre);

      // Si es del tipo  variable = numero
    } else if(token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL) {
      char texto_num[50];
      valor_num.tipo = TIPO_NUMERO;
      obtener_id(token_actual, texto_num);
      valor_num.dato.numero = atof(texto_num);

      // Si es del tipo  variable = "texto"
    } else{
      valor_num.tipo = TIPO_TEXTO;
      char* texto_temp = malloc(token_actual.longitud + 1);
      strncpy(texto_temp, token_actual.inicio, token_actual.longitud);
      texto_temp[token_actual.longitud] = '\0';
      valor_num.dato.texto = texto_temp;
    }

    // Guardar la variable con el valor calculado en todo lo anterior
    guardar_variable(nombre, valor_num);

    // Si era texto, liberar el espacio de la variable temporal
    if(token_actual.tipo == TOKEN_TEXTO) {
      free(valor_num.dato.texto);
    }

    // Avanzar el token
    token_actual = llamar_funciones();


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

  // Si es del tipo  imprimir numero
  if (token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL) {
    char texto_num[50];
    obtener_id(token_actual, texto_num);
    printf("%g\n", atof(texto_num));
    token_actual = llamar_funciones();

    // Si es del tipo  imprimir "texto"
  } else if (token_actual.tipo == TOKEN_TEXTO) {
    printf("%.*s\n", token_actual.longitud, token_actual.inicio);
    token_actual = llamar_funciones();

    // Si es del tipo  imprimir variable
  } else if (token_actual.tipo == TOKEN_ID) {
    char nombre[50];
    obtener_id(token_actual, nombre);
    Valor val = buscar_variable(nombre);
    if(val.tipo == TIPO_NUMERO){
      printf("%g\n", val.dato.numero);
    }else if(val.tipo == TIPO_TEXTO){
      printf("%s\n", val.dato.texto);
    }else{
      printf(
        "ERROR: No se encuentra la variable que se quiere imprimir. "
        "SOLUCION: Comprueba que has escrito bien el nombre de la variable " 
        "o pon un nombre de una variable que ya hayas creado. "
        "Linea: %d. \n", token_actual.linea);
      exit(1);
    }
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
  Valor existe = buscar_variable(nombre);  // Comprueba que exista
  if(existe.tipo == TIPO_NULO){
    exit(1); // Parar el programa si no existe esa variable
  }
  consumir(TOKEN_ID,
           "ERROR: Nombre de variable no esta. SOLUCION: pon el nombre de "
           "variable antes del '='.");
  consumir(TOKEN_IGUAL,
           "ERROR: No hay signo '=' despues del nombre de la variable. "
           "SOLUCION: Pon el signo '=' despues del nombre para cambiar la "
           "variable de valor.");

  if (token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
      token_actual.tipo == TOKEN_ID || token_actual.tipo == TOKEN_TEXTO) {
    Valor nuevo_val;

    // Si es del tipo  variable = variable
    if (token_actual.tipo == TOKEN_ID) {
      char otro_nombre[50];
      obtener_id(token_actual, otro_nombre);
      nuevo_val = buscar_variable(otro_nombre);

      // Si es del tipo  variable = numero
    } else if(token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL){
      char texto_num[50];
      obtener_id(token_actual, texto_num);
      nuevo_val.dato.numero = atof(texto_num);
      nuevo_val.tipo = TIPO_NUMERO;

      // Si es del tipo  variable = "texto"
    } else{
      nuevo_val.tipo = TIPO_TEXTO;
      char* temp = malloc(token_actual.longitud + 1);
      strncpy(temp, token_actual.inicio, token_actual.longitud);
      temp[token_actual.longitud] = '\0';
      nuevo_val.dato.texto = temp;
    }
    guardar_variable(nombre, nuevo_val);

    // Liberar memoria de la variable temporal usada para guardar el texto
    if(token_actual.tipo == TOKEN_TEXTO){
      free(nuevo_val.dato.texto);
    }

    // Continuar
    token_actual = llamar_funciones();
  }
}

// Ejecutar todas las funciones predefinidas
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