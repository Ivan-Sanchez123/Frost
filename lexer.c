#include "lexer.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
//Cosas que detectará el lenguaje

Analizador mi_analizador;
Token token_actual;
//Comprobamos si un caracter es numero
int es_entero(char c) {
    return c >= '0' && c <= '9';
}
void inicializar_analizador(const char* fuente) {
    mi_analizador.inicio = fuente;
    mi_analizador.actual = fuente;
    mi_analizador.linea = 1;
}

//Avanzamos y devuelve el valor anterior
char avanzar() {
    mi_analizador.actual++;
    return mi_analizador.actual[-1];
}

//Miramos el caracter actual sin mover el puntero
char caracter_actual() {
    return *mi_analizador.actual;
}

//Mira el caracter que sigue al actual
char caracter_siguiente() {
    if (*mi_analizador.actual == '\0') return '\0';
    return mi_analizador.actual[1];
}


Token token_simple(TipoToken tipo) {
    Token mi_token;
    mi_token.tipo = tipo;
    mi_token.linea = mi_analizador.linea;
    // IMPORTANTE: El símbolo está un paso atrás de donde está el lector ahora
    mi_token.inicio = (char*)mi_analizador.actual - 1; 
    mi_token.longitud = 1;
    return mi_token;
}




//Funcion que salta los espacios, tabuladores, saltos de linea...
void saltar_espacios() {
    // Mientras lo que vea el analizador sea un espacio o salto de línea...
    while (caracter_actual() == ' ' || caracter_actual() == '\t' || 
           caracter_actual() == '\r' || caracter_actual() == '\n') {
        
        char c = caracter_actual(); // Guardamos el caracter en una variable 'c'

        if (c == '\n') {
            mi_analizador.linea++; // Si es salto de línea, sumamos la cuenta
        }
        
        // En cualquier caso (espacio o salto), avanzamos el puntero
        mi_analizador.actual++;
    }
}
Token detectar_palabra(){

    saltar_espacios();


    if(caracter_actual() == '"'){

        mi_analizador.actual++;
        const char* inicio_texto = mi_analizador.actual;

        while(caracter_actual() != '"' && caracter_actual() != '\0'){

            mi_analizador.actual++;
        }

        Token mi_token;
        mi_token.tipo = TOKEN_TEXTO;
        mi_token.inicio = (char*)inicio_texto;
        mi_token.longitud = mi_analizador.actual - inicio_texto;
        mi_token.linea = mi_analizador.linea;

        if(caracter_actual() == '"'){
            mi_analizador.actual++;
        }

        return mi_token;
    }

    Token error_token;
    error_token.tipo = TOKEN_ERROR;
    return error_token;
}


Token detectar_crear_o_id(){

    saltar_espacios();

    const char* inicio_texto = mi_analizador.actual;

    if(isalpha(caracter_actual())){

        mi_analizador.actual++;

        while(isalnum(caracter_actual())){
            mi_analizador.actual++;
        }
    }
    int longitud = mi_analizador.actual - inicio_texto;
    if(longitud == 5 && strncmp(inicio_texto, "crear", 5) == 0){
        Token crear_token;
        crear_token.tipo = TOKEN_CREAR;
        crear_token.longitud = longitud;
        crear_token.inicio = (char*)inicio_texto;
        crear_token.linea = mi_analizador.linea;
        return crear_token;
    }
    if(longitud == 8 && strncmp(inicio_texto, "imprimir", 8) == 0){
        Token imprimir_token;
        imprimir_token.inicio = (char*)inicio_texto;
        imprimir_token.linea = mi_analizador.linea;
        imprimir_token.longitud = longitud;
        imprimir_token.tipo = TOKEN_IMPRIMIR;
        return imprimir_token;
    }
    Token id_token;
    id_token.tipo = TOKEN_ID;
    id_token.longitud = longitud;
    id_token.inicio = (char*)inicio_texto;
    id_token.linea = mi_analizador.linea;
    return id_token;
}


Token detectar_numero_o_decimal(){
    saltar_espacios();
    const char* inicio_numero = mi_analizador.actual;

    if(isdigit(caracter_actual())){
        while(isdigit(caracter_actual())){
            mi_analizador.actual++;
        }
        if(caracter_actual() == '.'){
            if(isdigit(caracter_siguiente())){
                mi_analizador.actual++;
                while(isdigit(caracter_actual())){
                    mi_analizador.actual++;
                }
                Token decimal_token;
                decimal_token.tipo = TOKEN_DECIMAL;
                decimal_token.longitud = mi_analizador.actual - inicio_numero;
                decimal_token.linea = mi_analizador.linea;
                decimal_token.inicio = (char*)inicio_numero;
                return decimal_token;
            }else{
                mi_analizador.actual++;
                Token error_token;
                error_token.tipo = TOKEN_ERROR;
                return error_token;
            }
        }else{
            Token entero_token;
            entero_token.tipo = TOKEN_ENTERO;
            entero_token.longitud = mi_analizador.actual - inicio_numero;
            entero_token.linea = mi_analizador.linea;
            entero_token.inicio = (char*)inicio_numero;
            return entero_token;
        }
    }
    Token error_token;
    error_token.tipo = TOKEN_ERROR;
    return error_token;
}


Token llamar_funciones(){
    saltar_espacios();
    if(caracter_actual() == '\0'){
        Token fin;
        fin.tipo = TOKEN_FIN_ARCHIVO;
        return fin;
    }
    char c = caracter_actual();
    if(isalpha(c)) return detectar_crear_o_id();
    if(isdigit(c)) return detectar_numero_o_decimal();
    if(c == '"') return detectar_palabra();
    switch(c){
        case '+':
            mi_analizador.actual++;
            return token_simple(TOKEN_SUMA);
            break;
        case '-':
            mi_analizador.actual++;
            return token_simple(TOKEN_RESTA);
            break;
        case '*':
            mi_analizador.actual++;
            return token_simple(TOKEN_MULTIPLICACION);
            break;
        case '/':
            mi_analizador.actual++;
            return token_simple(TOKEN_DIVISION);
            break;
        case '=':
            mi_analizador.actual++;
            return token_simple(TOKEN_IGUAL);
            break;
        default:
            return token_simple(TOKEN_ERROR);
    }
}
