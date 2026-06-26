#ifndef AFN_H
#define AFN_H

#include <stdio.h>
#include "regex_tree.h"

/* AFN representado con lista de transiciones por estado.
 * Simbolo 'E' indica una transicion epsilon. */

typedef struct Transicion {
    char simbolo;                  /* 'a'-'z', '0'-'9', o 'E' (epsilon) */
    struct Estado *destino;
    struct Transicion *siguiente;
} Transicion;

typedef struct Estado {
    int id;                        /* identificador unico y global, usado en el dot */
    Transicion *transiciones;
} Estado;

typedef struct AFN {
    Estado **estados;              /* estados que pertenecen a este AFN */
    int n, cap;
    Estado *inicial;
    Estado *final;                 /* la construccion de Thompson garantiza un solo final */
} AFN;

Estado* crearEstado(void);
void agregarTransicionAFN(Estado *origen, char simbolo, Estado *destino);

/* Casos base */
AFN* afnSimbolo(char c);
AFN* afnEpsilonLang(void);

/* Operaciones entre AFNs; tambien se usan dentro de thompson() para
 * traducir los operadores |, . y * del arbol de la expresion regular. */
AFN* afnUnion(AFN *a, AFN *b);
AFN* afnConcatenacion(AFN *a, AFN *b);
AFN* afnClausura(AFN *a);

/* Algoritmo de Thompson: convierte el arbol de la ER en un AFN */
AFN* thompson(Nodo *arbol);

void imprimirAFNDot(AFN *afn, FILE *f);

/* Cantidad total de estados creados durante la ejecucion (ids 0..total-1) */
int totalEstadosAFN(void);

#endif
