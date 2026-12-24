#include "parser.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "memoria.h"
#include "config.h"

// Comprueba si el token de argumento coincide
void consumir(TipoToken token, const char* mensaje_error) {
  if(token_actual.tipo == token){
    token_actual = llamar_funciones();
  }else{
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

// Funcion para pasar de TOKEN_ENTERO o TOKEN_DECIMAL o TOKEN_ID a double
double obtener_valor_final(Token token_a_comprobar){
  if(token_a_comprobar.tipo == TOKEN_ENTERO || token_a_comprobar.tipo == TOKEN_DECIMAL){

    // Temporal para poder saber el valor del numero
    char temp[50];
    obtener_id(token_a_comprobar, temp);
    return atof(temp);
  }else if(token_a_comprobar.tipo == TOKEN_ID){

    // Temporal para poder saber el valor de la variable
    char temp[50];
    obtener_id(token_a_comprobar, temp);
    Valor val = buscar_variable(temp);

    // Si es numero
    if(val.tipo == TIPO_NUMERO){
      return val.dato.numero;

      // Si es texto
    }else if(val.tipo == TIPO_TEXTO){
      return atof(val.dato.texto);

      // Si es nulo (no existe)
    }else{
      printf(
        "ERROR: La variable no esta definida. SOLUCION: Cambia la variable o creala para poder usarla. Linea: %d.\n",
        token_a_comprobar.linea
      );
      exit(1);
    }
  }
  return 0;
}

// Recibe 2 numeros en formato texto y un operador, los pasa a numero y devuelve el resultado de la operacion
double detectar_operacion(double primero, Token operador, double segundo) {
  if(operador.tipo == TOKEN_SUMA){
    return primero + segundo;
  }
  if(operador.tipo == TOKEN_RESTA){
    return primero - segundo;
  }
  if(operador.tipo == TOKEN_MULTIPLICACION){
    return primero * segundo;
  }
  if(operador.tipo == TOKEN_DIVISION){
    if(segundo == 0){
      printf("ERROR: No se puede dividir entre cero. SOLUCION: Asegurate de que el divisor no sea 0. Linea: %d.\n", operador.linea);
      return 0;
    }
    return primero / segundo;
  }
  printf(
      "ERROR: Operador no reconocido. SOLUCION: Cambia el operador por +, -, "
      "*, o /. Linea: %d.\n",
      token_actual.linea);
  return 0;
}

// Funcion para resolver parentesis, negativos, numeros y variables
double evaluar_factor() {
  // Si empieza por parentesis abierto '('
  if(token_actual.tipo == TOKEN_PAREN_IZQ){
    consumir(TOKEN_PAREN_IZQ,
             "ERROR: Parentesis de apertura no valido. SOLUCION: Usa '(' "
             "para abrir una operacion.");
    double resultado = evaluar_matematica();
    consumir(TOKEN_PAREN_DER,
             "ERROR: Falta cerrar un parentesis. SOLUCION: Añade ')' al "
             "final de la operacion.");
    return resultado;
  }

  // Si es un numero negativo (ej. -5 o -(2 + 3))
  if(token_actual.tipo == TOKEN_RESTA){
    consumir(TOKEN_RESTA,
             "ERROR: Signo negativo no valido. SOLUCION: Pon un numero o "
             "parentesis despues de '-'.");
    return -evaluar_factor();
  }

  // Si es un numero o una variable
  double valor = obtener_valor_final(token_actual);
  consumir(token_actual.tipo,
           "ERROR: Operando no valido. SOLUCION: Pon un numero, una variable "
           "o un parentesis.");
  return valor;
}

// Funcion para resolver multiplicaciones y divisiones antes que sumas y restas
double evaluar_termino() {
  double primero = evaluar_factor();

  while(token_actual.tipo == TOKEN_MULTIPLICACION ||
        token_actual.tipo == TOKEN_DIVISION){
    Token op = token_actual;
    consumir(op.tipo,
             "ERROR: Operador no valido. SOLUCION: Pon '*' o '/'.");
    double segundo = evaluar_factor();
    primero = detectar_operacion(primero, op, segundo);
  }

  return primero;
}

// Funcion para detectar operaciones y llamar a detectar_operacion
double evaluar_matematica() {
  double primero = evaluar_termino();

  while(token_actual.tipo == TOKEN_SUMA || token_actual.tipo == TOKEN_RESTA){
    Token op = token_actual;
    consumir(op.tipo, "ERROR: Operador no valido. SOLUCION: Pon '+' o '-'.");
    double segundo = evaluar_termino();
    primero = detectar_operacion(primero, op, segundo);
  }

  return primero;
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

  if(token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
     token_actual.tipo == TOKEN_ID || token_actual.tipo == TOKEN_TEXTO ||
     token_actual.tipo == TOKEN_LEER || token_actual.tipo == TOKEN_PAREN_IZQ ||
     token_actual.tipo == TOKEN_RESTA || token_actual.tipo == TOKEN_TIPO ||
     token_actual.tipo == TOKEN_VERDADERO || token_actual.tipo == TOKEN_FALSO){

    Valor valor_final;

    // Si es del tipo  variable = variable
    if(token_actual.tipo == TOKEN_ID){

      char otro_nombre[50];
      obtener_id(token_actual, otro_nombre);

      // Si la variable es de tipo numero
      if(buscar_variable(otro_nombre).tipo == TIPO_NUMERO){
        valor_final.dato.numero = evaluar_matematica();
        valor_final.tipo = TIPO_NUMERO;

        // Si la variable es tipo texto
      }else if(buscar_variable(otro_nombre).tipo == TIPO_TEXTO){
        valor_final = buscar_variable(otro_nombre);
        token_actual = llamar_funciones();

        // Si la variable no esta definida
      }else{
        printf(
          "ERROR: La variable '%s' no existe. SOLUCION: Creala antes de "
          "asignarla a otra variable. Linea %d.\n", otro_nombre, token_actual.linea
        );
        exit(1);
      }

      // Si es del tipo  variable = numero
    }else if(token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
             token_actual.tipo == TOKEN_PAREN_IZQ || token_actual.tipo == TOKEN_RESTA){
      valor_final.tipo = TIPO_NUMERO;
      valor_final.dato.numero = evaluar_matematica();

      // Si es del tipo  variable = "texto"
    }else if(token_actual.tipo == TOKEN_TEXTO){
      valor_final.tipo = TIPO_TEXTO;
      char* texto_temp = malloc(token_actual.longitud + 1);
      strncpy(texto_temp, token_actual.inicio, token_actual.longitud);
      texto_temp[token_actual.longitud] = '\0';
      valor_final.dato.texto = texto_temp;

      guardar_variable(nombre, valor_final);
      free(texto_temp);
      token_actual = llamar_funciones();
      return;

      // Si es del tipo variable = leer(mensaje)
    }else if(token_actual.tipo == TOKEN_LEER){
      valor_final = evaluar_lectura();
      guardar_variable(nombre, valor_final);
      if(valor_final.tipo == TIPO_TEXTO){
        free(valor_final.dato.texto);
      }
      return;
    }else if(token_actual.tipo == TOKEN_TIPO){
      valor_final.tipo = TIPO_TEXTO;
      valor_final.dato.texto = (char*)evaluar_tipo();
      guardar_variable(nombre, valor_final);
      return;
    }else if(token_actual.tipo == TOKEN_VERDADERO){
      valor_final.tipo = TIPO_BOOLEANO;
      valor_final.dato.booleano = 1;
      token_actual = llamar_funciones();
    }else if(token_actual.tipo == TOKEN_FALSO){
      valor_final.tipo = TIPO_BOOLEANO;
      valor_final.dato.booleano = 0;
      token_actual = llamar_funciones();
    }

    // Guardar la variable con el valor calculado en todo lo anterior
    guardar_variable(nombre, valor_final);

  }else{
    printf(
        "ERROR: Tipo de dato no corresponde con el valor de una variable. "
        "SOLUCION: Pon un numero entero, un numero decimal o el nombre de "
        "otra variable. Linea: %d.\n",
        token_actual.linea);
    exit(1);
  }
}

// Verifica estructura imprimir -> ( -> cosas -> )
void validar_impresion(){
  consumir(TOKEN_IMPRIMIR,
           "ERROR: Comando 'imprimir' no identificado. SOLUCION: Pon la "
           "palabra 'imprimir' antes de la cosa que quieras imprimir.");
  consumir(TOKEN_PAREN_IZQ,
           "ERROR: Falta abrir parentesis en 'imprimir'. SOLUCION: Escribe "
           "imprimir(...) poniendo lo que quieras mostrar dentro.");

  // Si es del tipo imprimir(numero)
  if(token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
     token_actual.tipo == TOKEN_PAREN_IZQ || token_actual.tipo == TOKEN_RESTA){
    printf("%g\n", evaluar_matematica());

    // Si es del tipo imprimir("texto")
  }else if(token_actual.tipo == TOKEN_TEXTO){
    printf("%.*s\n", token_actual.longitud, token_actual.inicio);
    token_actual = llamar_funciones();

    // Si es del tipo imprimir(variable)
  }else if(token_actual.tipo == TOKEN_ID){
    char nombre[50];
    obtener_id(token_actual, nombre);
    Valor val = buscar_variable(nombre);

    // Si la variable es numero
    if(val.tipo == TIPO_NUMERO){
      printf("%g\n", evaluar_matematica());

      // Si la variable es texto
    }else if(val.tipo == TIPO_TEXTO){
      printf("%s\n", val.dato.texto);
      token_actual = llamar_funciones();

      // Si la variable es booleana
    }else if(val.tipo == TIPO_BOOLEANO){
      if(val.dato.booleano == 1){
        printf("verdadero\n");
      }else{
        printf("falso\n");
      }
      token_actual = llamar_funciones();
      // Si la variable no esta definida
    }else{
      printf(
        "ERROR: No se encuentra la variable que se quiere imprimir. "
        "SOLUCION: Comprueba que has escrito bien el nombre de la variable " 
        "o pon un nombre de una variable que ya hayas creado. "
        "Linea: %d.\n", token_actual.linea);
      exit(1);
    }

    // Si es imprimir(leer(mensaje))
  }else if(token_actual.tipo == TOKEN_LEER){
    Valor temp = evaluar_lectura();
    if(temp.tipo == TIPO_NUMERO){
      printf("%g\n", temp.dato.numero);
    }else if(temp.tipo == TIPO_TEXTO){
      printf("%s\n", temp.dato.texto);
      free(temp.dato.texto);
    }

  }else if(token_actual.tipo == TOKEN_TIPO){
    printf("%s\n", evaluar_tipo());
  
  }else{
    printf(
        "ERROR: No es posible imprimir el tipo de dato introducido. SOLUCION: "
        "Pon un numero entero, un numero decimal, un texto entre comillas "
        "dobles (\") o el nombre de otra variable dentro de imprimir(...). Linea: %d.\n",
        token_actual.linea);
    exit(1);
  }

  consumir(TOKEN_PAREN_DER,
           "ERROR: Falta cerrar el parentesis de 'imprimir'. SOLUCION: Añade "
           "')' al final de imprimir(...).");
}

// Verifica estructura variable -> = -> valor / variable
void validar_reasignacion() {
  char nombre[50];
  obtener_id(token_actual, nombre);
  Valor existe = buscar_variable(nombre);  // Comprueba que exista
  if(existe.tipo == TIPO_NULO){
    printf(
        "ERROR: La variable '%s' no existe. SOLUCION: Creala primero con "
        "'crear %s = ...'. Linea: %d.\n",
        nombre, nombre, token_actual.linea);
    exit(1); // Parar el programa si no existe esa variable
  }
  consumir(TOKEN_ID,
           "ERROR: Nombre de variable no esta. SOLUCION: pon el nombre de "
           "variable antes del '='.");
  
  // Si el token siguiente es un igual (variable = algo);
  if(token_actual.tipo == TOKEN_IGUAL){
    consumir(TOKEN_IGUAL,
           "ERROR: No hay signo '=' despues del nombre de la variable. "
           "SOLUCION: Pon el signo '=' despues del nombre para cambiar la "
           "variable de valor.");

    if(token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
       token_actual.tipo == TOKEN_ID || token_actual.tipo == TOKEN_TEXTO ||
       token_actual.tipo == TOKEN_LEER || token_actual.tipo == TOKEN_PAREN_IZQ ||
       token_actual.tipo == TOKEN_RESTA || token_actual.tipo == TOKEN_TIPO){
      Valor nuevo_val;

      // Si es del tipo variable = variable
      if(token_actual.tipo == TOKEN_ID){
        char otro_nombre[50];
        obtener_id(token_actual, otro_nombre);
        Valor buscada = buscar_variable(otro_nombre);
        if(buscada.tipo == TIPO_NUMERO){
          nuevo_val.tipo = TIPO_NUMERO;
          nuevo_val.dato.numero = evaluar_matematica();
        }else if(buscada.tipo == TIPO_TEXTO){
          nuevo_val = buscada;
          token_actual = llamar_funciones();
        }else{
          printf(
              "ERROR: La variable '%s' no existe. SOLUCION: Creala antes de "
              "asignarla a otra variable. Linea: %d.\n",
              otro_nombre, token_actual.linea);
          exit(1);
        }

        // Si es del tipo variable = numero / parentesis / negativo
      }else if(token_actual.tipo == TOKEN_ENTERO || token_actual.tipo == TOKEN_DECIMAL ||
               token_actual.tipo == TOKEN_PAREN_IZQ || token_actual.tipo == TOKEN_RESTA){
        nuevo_val.dato.numero = evaluar_matematica();
        nuevo_val.tipo = TIPO_NUMERO;

        // Si es del tipo variable = "texto"
      }else if(token_actual.tipo == TOKEN_TEXTO){
        nuevo_val.tipo = TIPO_TEXTO;
        char* temp = malloc(token_actual.longitud + 1);
        strncpy(temp, token_actual.inicio, token_actual.longitud);
        temp[token_actual.longitud] = '\0';
        nuevo_val.dato.texto = temp;

        guardar_variable(nombre, nuevo_val);
        free(temp);
        token_actual = llamar_funciones();
        return;

        // Si es del tipo variable = leer(mensaje)
      }else if(token_actual.tipo == TOKEN_LEER){
        nuevo_val = evaluar_lectura();
        guardar_variable(nombre, nuevo_val);
        if(nuevo_val.tipo == TIPO_TEXTO){
          free(nuevo_val.dato.texto);
        }
        return;
      }else if(token_actual.tipo == TOKEN_TIPO){
        nuevo_val.tipo = TIPO_TEXTO;
        nuevo_val.dato.texto = (char*)evaluar_tipo();
        guardar_variable(nombre, nuevo_val);
        return;
      }

      guardar_variable(nombre, nuevo_val);

    }else{
      printf(
          "ERROR: Tipo de dato no corresponde con el valor de una variable. "
          "SOLUCION: Pon un numero entero, un numero decimal, un texto o el "
          "nombre de otra variable. Linea: %d.\n",
          token_actual.linea);
      exit(1);
    }
  
  // Si tiene la estructura variable (+,-,*,/) algo
  }else if(token_actual.tipo == TOKEN_SUMA || token_actual.tipo == TOKEN_RESTA ||
           token_actual.tipo == TOKEN_MULTIPLICACION || token_actual.tipo == TOKEN_DIVISION){
    if(existe.tipo != TIPO_NUMERO){
      printf(
          "ERROR: No puedes hacer operaciones matematicas con la variable de "
          "texto '%s'. SOLUCION: Usa una variable numerica. Linea: %d.\n",
          nombre, token_actual.linea);
      exit(1);
    }
    Token op = token_actual;
    consumir(op.tipo, "ERROR: Operador no valido. SOLUCION: Cambia el operador por '+', '-', '*' o '/'.");
    double segundo = obtener_valor_final(token_actual);
    consumir(token_actual.tipo, "ERROR: Segundo termino no valido. SOLUCION: Cambia el segundo termino por un numero o variable que ya hayas creado.");
    Valor nuevo_val;
    nuevo_val.tipo = TIPO_NUMERO;
    nuevo_val.dato.numero = detectar_operacion(existe.dato.numero, op, segundo);
    guardar_variable(nombre, nuevo_val);
  }else{
    printf(
        "ERROR: Se esperaba '=' o un operador (+, -, *, /) despues de '%s'. "
        "SOLUCION: Escribe '%s = valor' o '%s + 1'. Linea: %d.\n",
        nombre, nombre, nombre, token_actual.linea);
    exit(1);
  }
}

// Funcion para leer entrada del teclado (input)
Valor evaluar_lectura(){
  consumir(TOKEN_LEER, "ERROR: No se encuentra el comando 'leer'. SOLUCION: Escribe leer(...) para pedir datos.");
  consumir(TOKEN_PAREN_IZQ, "ERROR: Falta abrir parentesis en 'leer'. SOLUCION: Escribe leer(\"mensaje\") o leer().");
  if(token_actual.tipo == TOKEN_TEXTO){
    printf("%.*s", token_actual.longitud, token_actual.inicio);
    consumir(TOKEN_TEXTO, "ERROR: Mensaje de recibida no definido. SOLUCION: Pon un mensaje de recibida valido.");
  }
  consumir(TOKEN_PAREN_DER, "ERROR: Falta cerrar el parentesis de 'leer'. SOLUCION: Añade ')' al final de leer(...).");

  char entrada[256];
  Valor resultado;
  fgets(entrada, sizeof(entrada), stdin);
  entrada[strcspn(entrada, "\n")] = '\0';
  char* fin_ptr;
  double num = strtod(entrada, &fin_ptr);
  if(entrada[0] != '\0' && *fin_ptr == '\0'){
    resultado.tipo = TIPO_NUMERO;
    resultado.dato.numero = num;
  }else{
    resultado.tipo = TIPO_TEXTO;
    resultado.dato.texto = malloc(strlen(entrada) + 1);
    strcpy(resultado.dato.texto, entrada);
  }
  return resultado;
}

// Funcion para comprobar el comando  tipo(variable)
const char* evaluar_tipo(){
  consumir(TOKEN_TIPO, "ERROR: No se detecto el comando tipo(). SOLUCION: Agrega el comando tipo() para saber el tipo de tu variable");
  consumir(TOKEN_PAREN_IZQ, "ERROR: No se detecto el caracter '(' despues de tipo. SOLUCION: Agrega el caracter '(' antes de poner tu variable.");
  char nombre[50];
  obtener_id(token_actual, nombre);
  consumir(TOKEN_ID, "ERROR: No se encuentra la variable de la que quieres saber el tipo. SOLUCION: Introduce tu variable en el comando tipo(variable) para saber su tipo.");
  consumir(TOKEN_PAREN_DER, "ERROR: No se detecto el caracter ')' despues del comando tipo. SOLUCION: Agrega el caracter ')' despues del comando tipo.");
  Valor val = buscar_variable(nombre);

  // Si es numero
  if(val.tipo == TIPO_NUMERO){
    return "numero";

    // Si es texto
  }else if(val.tipo == TIPO_TEXTO){
    return "texto";

    // Si es booleano
  }else if(val.tipo == TIPO_BOOLEANO){
    return "booleano";
    
    // Si es nulo
  }else{
    return "nulo";
  }
}

// Prototipo de funcion para que se pueda llamar arriba aunque este definida abajo
int evaluar_condicion();

// Resuelve una unica comparacion basica sin parentesis
int evaluar_comparacion(){
  int es_texto = 0;
  int es_booleano = 0;

  if(token_actual.tipo == TOKEN_TEXTO){
    es_texto = 1;
  }else if(token_actual.tipo == TOKEN_VERDADERO || token_actual.tipo == TOKEN_FALSO){
    es_booleano = 1;
  }else if(token_actual.tipo == TOKEN_ID){
    char temp[50];
    obtener_id(token_actual, temp);
    Valor val = buscar_variable(temp);
    if(val.tipo == TIPO_TEXTO){
      es_texto = 1;
    }else if(val.tipo == TIPO_BOOLEANO){
      es_booleano = 1;
    }else if(val.tipo == TIPO_NULO){
      printf("ERROR: La variable '%s' no existe. SOLUCION: Creala antes de compararla. Linea: %d.\n", temp, token_actual.linea);
      exit(1);
    }
  }

  if(es_booleano == 1){
    int izq = 0;
    int der = 0;

    if(token_actual.tipo == TOKEN_VERDADERO){
      izq = 1;
    }else if(token_actual.tipo == TOKEN_FALSO){
      izq = 0;
    }else if(token_actual.tipo == TOKEN_ID){
      char nombre_izq[50];
      obtener_id(token_actual, nombre_izq);
      Valor val_izq = buscar_variable(nombre_izq);
      izq = val_izq.dato.booleano;
    }
    token_actual = llamar_funciones();

    if(token_actual.tipo != TOKEN_IGUAL_IGUAL && token_actual.tipo != TOKEN_DIFERENTE){
      if(token_actual.tipo == TOKEN_MAYOR || token_actual.tipo == TOKEN_MENOR ||
         token_actual.tipo == TOKEN_MAYOR_IGUAL || token_actual.tipo == TOKEN_MENOR_IGUAL){
        printf("ERROR: Comparador no valido para booleanos. SOLUCION: Usa '==' o '!='. Linea: %d.\n", token_actual.linea);
        exit(1);
      }
      return izq;
    }

    TipoToken op = token_actual.tipo;
    token_actual = llamar_funciones();

    if(token_actual.tipo == TOKEN_VERDADERO){
      der = 1;
    }else if(token_actual.tipo == TOKEN_FALSO){
      der = 0;
    }else if(token_actual.tipo == TOKEN_ID){
      char nombre_der[50];
      obtener_id(token_actual, nombre_der);
      Valor val_der = buscar_variable(nombre_der);
      if(val_der.tipo != TIPO_BOOLEANO){
        printf("ERROR: No se puede comparar un booleano con otro tipo de dato. SOLUCION: Comparalo con 'verdadero', 'falso' u otra variable booleana. Linea: %d.\n", token_actual.linea);
        exit(1);
      }
      der = val_der.dato.booleano;
    }else{
      printf("ERROR: Valor no valido tras el comparador booleano. SOLUCION: Usa 'verdadero', 'falso' o una variable booleana. Linea: %d.\n", token_actual.linea);
      exit(1);
    }
    token_actual = llamar_funciones();

    if(op == TOKEN_IGUAL_IGUAL){
      return izq == der;
    }else{
      return izq != der;
    }
  }

  if(es_texto == 1){
    char izq[256];
    char der[256];

    if(token_actual.tipo == TOKEN_TEXTO){
      obtener_id(token_actual, izq);
    }else if(token_actual.tipo == TOKEN_ID){
      char nombre_izq[50];
      obtener_id(token_actual, nombre_izq);
      Valor val_izq = buscar_variable(nombre_izq);
      strcpy(izq, val_izq.dato.texto);
    }
    token_actual = llamar_funciones();

    if(token_actual.tipo != TOKEN_IGUAL_IGUAL && token_actual.tipo != TOKEN_DIFERENTE){
      printf("ERROR: Comparador no valido para textos. SOLUCION: Usa '==' o '!='. Linea: %d.\n", token_actual.linea);
      exit(1);
    }
    TipoToken op = token_actual.tipo;
    token_actual = llamar_funciones();

    if(token_actual.tipo == TOKEN_TEXTO){
      obtener_id(token_actual, der);
    }else if(token_actual.tipo == TOKEN_ID){
      char nombre_der[50];
      obtener_id(token_actual, nombre_der);
      Valor val_der = buscar_variable(nombre_der);
      strcpy(der, val_der.dato.texto);
    }
    token_actual = llamar_funciones();

    if(op == TOKEN_IGUAL_IGUAL){
      return strcmp(izq, der) == 0;
    }else{
      return strcmp(izq, der) != 0;
    }
  }

  if(es_texto == 0 && es_booleano == 0){
    double izq = evaluar_matematica();

    TipoToken op = token_actual.tipo;
    if(op != TOKEN_IGUAL_IGUAL && op != TOKEN_DIFERENTE && op != TOKEN_MAYOR &&
      op != TOKEN_MENOR && op != TOKEN_MAYOR_IGUAL && op != TOKEN_MENOR_IGUAL){
      printf("ERROR: Falta un operador de comparacion valido. SOLUCION: Usa ==, !=, >, <, >= o <=. Linea: %d.\n", token_actual.linea);
      exit(1);
    }
    token_actual = llamar_funciones();

    double der = evaluar_matematica();

    if(op == TOKEN_IGUAL_IGUAL) return izq == der;
    if(op == TOKEN_DIFERENTE) return izq != der;
    if(op == TOKEN_MAYOR) return izq > der;
    if(op == TOKEN_MENOR) return izq < der;
    if(op == TOKEN_MAYOR_IGUAL) return izq >= der;
    if(op == TOKEN_MENOR_IGUAL) return izq <= der;
  }
  return 0;
}

// Distingue entre parentesis logicos y parentesis matematicos y llama a mas funciones
int evaluar_condicion_base(){
  if(token_actual.tipo == TOKEN_PAREN_IZQ){
    Analizador copia_a = mi_analizador;
    Token copia_t = token_actual;
    int nivel = 1;
    int es_logica = 0;

    token_actual = llamar_funciones();
    while(nivel > 0 && token_actual.tipo != TOKEN_FIN_ARCHIVO){
      if(token_actual.tipo == TOKEN_PAREN_IZQ){
        nivel++;
      }else if(token_actual.tipo == TOKEN_PAREN_DER){
        nivel--;
      }else if(token_actual.tipo == TOKEN_Y || token_actual.tipo == TOKEN_O || token_actual.tipo == TOKEN_NO ||
        token_actual.tipo == TOKEN_IGUAL_IGUAL || token_actual.tipo == TOKEN_DIFERENTE ||
        token_actual.tipo == TOKEN_MAYOR || token_actual.tipo == TOKEN_MENOR ||
        token_actual.tipo == TOKEN_MAYOR_IGUAL || token_actual.tipo == TOKEN_MENOR_IGUAL){
        es_logica = 1;
      }
      if(nivel > 0){
        token_actual = llamar_funciones();
      }
    }

    mi_analizador = copia_a;
    token_actual = copia_t;

    if(es_logica == 1){
      consumir(TOKEN_PAREN_IZQ, "ERROR: Falta parentesis de apertura. SOLUCION: Pon '(' al inicio de la condicion.");
      int res = evaluar_condicion();
      consumir(TOKEN_PAREN_DER, "ERROR: Falta cerrar el parentesis en la condicion. SOLUCION: Agrega ')' al final de la agrupacion.");
      return res;
    }
  }
  return evaluar_comparacion();
}

// Invierte el resultado de la comparacion cuando aparece "no"
int evaluar_not(){
  if(token_actual.tipo == TOKEN_NO){
    token_actual = llamar_funciones();
    return !evaluar_not();
  }else{
    return evaluar_condicion_base();
  }
}

// Evalua si las 2 partes se cumplen
int evaluar_and(){
  int izq = evaluar_not();
  while(token_actual.tipo == TOKEN_Y){
    token_actual = llamar_funciones();
    int der = evaluar_not();
    izq = (izq && der);
  }
  return izq;
}

// Evalua si alguna de las 2 partes se cumple
int evaluar_condicion(){
  int izq = evaluar_and();
  while(token_actual.tipo == TOKEN_O){
    token_actual = llamar_funciones();
    int der = evaluar_and();
    izq = (izq || der);
  }
  return izq;
}

// Funcion para saltar un bloque encerrado entre { }
void saltar_bloque(){
  token_actual = llamar_funciones();
  int contador_llaves = 1;
  while(contador_llaves != 0){
    if(token_actual.tipo == TOKEN_LLAVE_DER){
      contador_llaves--;
    }else if(token_actual.tipo == TOKEN_LLAVE_IZQ){
      contador_llaves++;
    }else if(token_actual.tipo == TOKEN_FIN_ARCHIVO){
      printf("ERROR: Falta cerrar una llave '}'. SOLUCION: Asegurate de cerrar todos los bloques con '}'. Linea: %d.\n", mi_analizador.linea);
      exit(1);
    }
    token_actual = llamar_funciones();
  }
}

// Ejecuta todas las instrucciones dentro de un bloque { }
void ejecutar_bloque(){
  consumir(TOKEN_LLAVE_IZQ,
           "ERROR: Falta abrir llave '{'. SOLUCION: Pon '{' para iniciar el bloque.");

  while(token_actual.tipo != TOKEN_LLAVE_DER && token_actual.tipo != TOKEN_FIN_ARCHIVO){
    if(token_actual.tipo == TOKEN_CREAR){
      validar_creacion();
    }else if(token_actual.tipo == TOKEN_IMPRIMIR){
      validar_impresion();
    }else if(token_actual.tipo == TOKEN_ID){
      validar_reasignacion();
    }else if(token_actual.tipo == TOKEN_SI){
      validar_si();
    }else{
      printf(
          "ERROR: Instruccion no reconocida dentro del bloque. SOLUCION: Usa "
          "comandos validos como 'crear', 'imprimir' o 'si'. Linea: %d.\n",
          token_actual.linea);
      exit(1);
    }
  }

  consumir(TOKEN_LLAVE_DER,
           "ERROR: Falta cerrar llave '}'. SOLUCION: Pon '}' al final del bloque.");
}

// Funcion para validar la estructura y ejecucion de un "si"
void validar_si(){
  consumir(TOKEN_SI, "ERROR: Comando 'si' no identificado. SOLUCION: Pon un 'si' antes de tu condicion para poder comprobarla.");
  consumir(TOKEN_PAREN_IZQ, "ERROR: Falta abrir parentesis despues del 'si'. SOLUCION: Pon el signo '(' despues de la palabra 'si'.");
  int condicion = evaluar_condicion();
  consumir(TOKEN_PAREN_DER, "ERROR: Falta cerrar el parentesis en 'si'. SOLUCION: Pon ')' despues de la condicion del 'si'.");

  if(token_actual.tipo != TOKEN_LLAVE_IZQ){
    printf("ERROR: Falta abrir la llave despues de la condicion. SOLUCION: Pon el signo '{' despues de la condicion. Linea: %d.\n", token_actual.linea);
    exit(1);
  }

  if(condicion == 1){
    ejecutar_bloque();
    if(token_actual.tipo == TOKEN_SINO){
      token_actual = llamar_funciones();
      if(token_actual.tipo != TOKEN_LLAVE_IZQ){
        printf("ERROR: Falta abrir la llave despues del 'sino'. SOLUCION: Pon el signo '{' despues del 'sino'. Linea: %d.\n", token_actual.linea);
        exit(1);
      }
      saltar_bloque();
    }
  }else if(condicion == 0){
    saltar_bloque();
    if(token_actual.tipo == TOKEN_SINO){
      token_actual = llamar_funciones();
      if(token_actual.tipo == TOKEN_LLAVE_IZQ){
        ejecutar_bloque();
      }else{
        printf("ERROR: Falta abrir la llave despues del 'sino'. SOLUCION: Pon el signo '{' despues de la palabra 'sino'. Linea: %d.\n", token_actual.linea);
        exit(1);
      }
    }
  }
}

// Funcion para validar el comando 'mientras'
void validar_mientras(){
  consumir(TOKEN_MIENTRAS, "ERROR: Comando 'mientras' no encontrado. SOLUCION: Agrega el comando 'mientras' antes de tu condicion.");
  Analizador copia_analizador = mi_analizador;
  Token copia_token = token_actual;
  while(1){
    consumir(TOKEN_PAREN_IZQ, "ERROR: Falta abrir parentesis antes de la condicion. SOLUCION: Pon el signo '(' antes de poner tu condicion.");
    int resultado = evaluar_condicion();
    consumir(TOKEN_PAREN_DER, "ERROR: Falta cerrar parentesis antes de la condicion. SOLUCION: Pon el signo ')' antes de poner tu condicion.");
    if(resultado == 1){
      ejecutar_bloque();
      mi_analizador = copia_analizador;
      token_actual = copia_token;
    }else{
      saltar_bloque();
      break;
    }
  }
}

// Ejecutar todas las funciones predefinidas
void parsear() {
  while(token_actual.tipo != TOKEN_FIN_ARCHIVO){
    if(token_actual.tipo == TOKEN_CREAR){
      validar_creacion();
    }else if(token_actual.tipo == TOKEN_IMPRIMIR){
      validar_impresion();
    }else if(token_actual.tipo == TOKEN_ID){
      validar_reasignacion();
    }else if(token_actual.tipo == TOKEN_SI){
      validar_si();
    }else if(token_actual.tipo == TOKEN_MIENTRAS){
      validar_mientras();
    }else{
      printf(
          "ERROR: Las funciones escritas no existen. SOLUCION: Prueba con "
          "palabras como 'crear' o 'imprimir'. Linea: %d.\n",
          token_actual.linea);
      exit(1);
    }
  }
}