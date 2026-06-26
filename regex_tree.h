#ifndef REGEX_TREE_H
#define REGEX_TREE_H

#include <stdio.h>

/* Arbol binario de una expresion regular.
 * Operadores soportados: union (|), concatenacion (.) y clausura de Kleene (*).
 * NODE_EPSILON representa lambda y se imprime como 'E' en el dot. */
typedef enum {
    NODE_CHAR,
    NODE_EPSILON,
    NODE_UNION,
    NODE_CONCAT,
    NODE_STAR
} TipoNodo;

typedef struct Nodo {
    TipoNodo tipo;
    char simbolo;        /* valido si tipo == NODE_CHAR (a-z, 0-9) */
    struct Nodo *izq;
    struct Nodo *der;     /* NULL para NODE_STAR, NODE_CHAR y NODE_EPSILON */
    int id;               /* identificador unico, usado al exportar a dot */
} Nodo;

Nodo* crearNodoChar(char c);
Nodo* crearNodoEpsilon(void);
Nodo* crearNodoUnion(Nodo *izq, Nodo *der);
Nodo* crearNodoConcat(Nodo *izq, Nodo *der);
Nodo* crearNodoStar(Nodo *hijo);

void imprimirArbolDot(Nodo *raiz, FILE *f);
void liberarArbol(Nodo *raiz);

#endif
