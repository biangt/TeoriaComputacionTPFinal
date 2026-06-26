#ifndef PARSER_H
#define PARSER_H

#include "regex_tree.h"

/* Parser LL(1) para expresiones regulares. Construye el arbol de la ER
 * mientras reconoce la entrada. Alfabeto: {a..z, 0..9}.
 * Retorna la raiz del arbol si 'expr' es valida, o NULL si hay error de sintaxis. */
Nodo* parsearER(const char *expr);

#endif
