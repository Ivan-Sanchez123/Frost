#ifndef LEXER_H
#define LEXER_H

typedef enum {
  TOKEN_ENTERO,
  TOKEN_DECIMAL,
  TOKEN_TEXTO,
  TOKEN_CREAR,
  TOKEN_LEER,
  TOKEN_ID,
  TOKEN_TIPO,
  TOKEN_IMPRIMIR,
  TOKEN_IGUAL,
  TOKEN_IGUAL_IGUAL,
  TOKEN_DIFERENTE,
  TOKEN_MAYOR,
  TOKEN_MENOR,
  TOKEN_MENOR_IGUAL,
  TOKEN_MAYOR_IGUAL,
  TOKEN_SI,
  TOKEN_O,
  TOKEN_Y,
  TOKEN_NO,
  TOKEN_VERDADERO,
  TOKEN_FALSO,
  TOKEN_SINO,
  TOKEN_MIENTRAS,
  TOKEN_LLAVE_IZQ,
  TOKEN_LLAVE_DER,
  TOKEN_PAREN_DER,
  TOKEN_PAREN_IZQ,
  TOKEN_CORCHETE_IZQ,
  TOKEN_CORCHETE_DER,
  TOKEN_COMA,
  TOKEN_SUMA,
  TOKEN_RESTA,
  TOKEN_DIVISION,
  TOKEN_MULTIPLICACION,
  TOKEN_FIN_ARCHIVO,
  TOKEN_ERROR
} TipoToken;

typedef struct {
  TipoToken tipo;
  char* inicio;
  int longitud;
  int linea;
} Token;

typedef struct {
  const char* inicio;
  const char* actual;
  int linea;
} Analizador;

// Avisamos al resto de archivos que estas variables existen
extern Analizador mi_analizador;
extern Token token_actual;

// Firmas de las funciones
void inicializar_analizador(const char* fuente);
Token llamar_funciones();

#endif