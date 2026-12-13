#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

void consumir(TipoToken token, const char* mensaje_error);
void obtener_id(Token t, char* destino);
double detectar_operacion(char* primero, Token operador, char* segundo);
void validar_creacion();
void validar_impresion();
void validar_reasignacion();
void parsear();

#endif