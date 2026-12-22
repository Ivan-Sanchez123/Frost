#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "memoria.h"

void consumir(TipoToken token, const char* mensaje_error);
void obtener_id(Token t, char* destino);
double detectar_operacion(double primero, Token operador, double segundo);
void validar_creacion();
void validar_impresion();
void validar_reasignacion();
void parsear();
double evaluar_factor();
double evaluar_termino();
double evaluar_matematica();
Valor evaluar_lectura();
const char* evaluar_tipo();
int evaluar_condicion();
void saltar_bloque();
void ejecutar_bloque();
void validar_si();
void validar_mientras();

#endif