#ifndef AFD_H
#define AFD_H

#include <stdio.h>
#include "afn.h"

/* AFD con tabla delta explicita. Cada estado del AFD es, internamente,
 * un subconjunto de estados del AFN (eso se resuelve durante la
 * construccion; hacia afuera el AFD solo expone estados 0..nEstados-1). */
typedef struct AFD {
    int nEstados;
    int **delta;         /* delta[estado][indiceSimbolo] -> estado destino, o -1 si no hay transicion */
    int *esFinal;         /* esFinal[estado] = 1 o 0 */
    int inicial;
    char alfabeto[40];    /* alfabeto deducido de las transiciones del AFN (sin la 'E') */
    int nSimbolos;
} AFD;

/* Construccion de subconjuntos (AFN -> AFD) */
AFD* afnAAfd(AFN *afn);

/* Recorrido iterativo: verifica si una cadena es aceptada */
int afdAcepta(AFD *afd, const char *cadena);

void imprimirAFDDot(AFD *afd, FILE *f);
void liberarAFD(AFD *afd);

#endif
