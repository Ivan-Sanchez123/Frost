#include "lexer.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
    while (1){
        char c = caracter_actual();

        if(c == ' ' || c == '\t' || c == '\r'){
            avanzar();
        }else if(c == '\n'){
            mi_analizador.linea++;
            avanzar();
        }else if(c == '#'){
            while(caracter_actual() != '\n' && caracter_actual() != '\0'){
                avanzar();
            }
        }else{
            break;
        }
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

    if(isalpha(caracter_actual()) || caracter_actual() == '_'){

        mi_analizador.actual++;

        while(isalnum(caracter_actual()) || caracter_actual() == '_'){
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
    if(longitud == 4 && strncmp(inicio_texto, "leer", 4) == 0){
        Token leer_token;
        leer_token.tipo = TOKEN_LEER;
        leer_token.longitud = longitud;
        leer_token.inicio = (char*)inicio_texto;
        leer_token.linea = mi_analizador.linea;
        return leer_token;
    }
    if(longitud == 4 && strncmp(inicio_texto, "tipo", 4) == 0){
        Token tipo_token;
        tipo_token.tipo = TOKEN_TIPO;
        tipo_token.longitud = longitud;
        tipo_token.inicio = (char*)inicio_texto;
        tipo_token.linea = mi_analizador.linea;
        return tipo_token;
    }
    if(longitud == 2 && strncmp(inicio_texto, "si", 2) == 0){
        Token si_token;
        si_token.tipo = TOKEN_SI;
        si_token.longitud = longitud;
        si_token.inicio = (char*)inicio_texto;
        si_token.linea = mi_analizador.linea;
        return si_token;
    }
    if(longitud == 4 && strncmp(inicio_texto, "sino", 4) == 0){
        Token sino_token;
        sino_token.tipo = TOKEN_SINO;
        sino_token.longitud = longitud;
        sino_token.inicio = (char*)inicio_texto;
        sino_token.linea = mi_analizador.linea;
        return sino_token;
    }
    if(longitud == 8 && strncmp(inicio_texto, "mientras", 8) == 0){
        Token mientras_token;
        mientras_token.tipo = TOKEN_MIENTRAS;
        mientras_token.longitud = longitud;
        mientras_token.inicio = (char*)inicio_texto;
        mientras_token.linea = mi_analizador.linea;
        return mientras_token;
    }
    if(longitud == 1 && strncmp(inicio_texto, "y", 1) == 0){
        Token y_token;
        y_token.tipo = TOKEN_Y;
        y_token.longitud = longitud;
        y_token.inicio = (char*)inicio_texto;
        y_token.linea = mi_analizador.linea;
        return y_token;
    }
    if(longitud == 1 && strncmp(inicio_texto, "o", 1) == 0){
        Token o_token;
        o_token.tipo = TOKEN_O;
        o_token.longitud = longitud;
        o_token.inicio = (char*)inicio_texto;
        o_token.linea = mi_analizador.linea;
        return o_token;
    }
    if(longitud == 2 && strncmp(inicio_texto, "no", 2) == 0){
        Token no_token;
        no_token.tipo = TOKEN_NO;
        no_token.longitud = longitud;
        no_token.inicio = (char*)inicio_texto;
        no_token.linea = mi_analizador.linea;
        return no_token;
    }
    if(longitud == 9 && strncmp(inicio_texto, "verdadero", 9) == 0){
        Token verd_token;
        verd_token.tipo = TOKEN_VERDADERO;
        verd_token.longitud = longitud;
        verd_token.inicio = (char*)inicio_texto;
        verd_token.linea = mi_analizador.linea;
        return verd_token;
    }
    if(longitud == 5 && strncmp(inicio_texto, "falso", 5) == 0){
        Token falso_token;
        falso_token.tipo = TOKEN_FALSO;
        falso_token.longitud = longitud;
        falso_token.inicio = (char*)inicio_texto;
        falso_token.linea = mi_analizador.linea;
        return falso_token;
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
    if(isalpha(c) || c == '_') return detectar_crear_o_id();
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
            if(caracter_siguiente() == '='){
                mi_analizador.actual += 2;
                Token t = token_simple(TOKEN_IGUAL_IGUAL);
                t.inicio = (char*)mi_analizador.actual - 2;
                t.longitud = 2;
                return t;
            }
            mi_analizador.actual++;
            return token_simple(TOKEN_IGUAL);
            break;
        case '(':
            mi_analizador.actual++;
            return token_simple(TOKEN_PAREN_IZQ);
            break;
        case ')':
            mi_analizador.actual++;
            return token_simple(TOKEN_PAREN_DER);
            break;
        case '!':
            if(caracter_siguiente() == '='){
                mi_analizador.actual += 2;
                Token t = token_simple(TOKEN_DIFERENTE);
                t.inicio = (char*)mi_analizador.actual - 2;
                t.longitud = 2;
                return t;
            }
            mi_analizador.actual++;
            return token_simple(TOKEN_ERROR);
            break;
        case '<':
            if(caracter_siguiente() == '='){
                mi_analizador.actual += 2;
                Token t = token_simple(TOKEN_MENOR_IGUAL);
                t.inicio = (char*)mi_analizador.actual - 2;
                t.longitud = 2;
                return t;
            }
            mi_analizador.actual++;
            return token_simple(TOKEN_MENOR);
            break;
        case '>':
            if(caracter_siguiente() == '='){
                mi_analizador.actual += 2;
                Token t = token_simple(TOKEN_MAYOR_IGUAL);
                t.inicio = (char*)mi_analizador.actual - 2;
                t.longitud = 2;
                return t;
            }
            mi_analizador.actual++;
            return token_simple(TOKEN_MAYOR);
            break;
        case '{':
            mi_analizador.actual++;
            return token_simple(TOKEN_LLAVE_IZQ);
            break;
        case '}':
            mi_analizador.actual++;
            return token_simple(TOKEN_LLAVE_DER);
            break;
        default:
            return token_simple(TOKEN_ERROR);
    }
}
