#include <stdio.h>
#include <stdlib.h>
#include "afn.h"

/* Contador global de estados: nunca se reinicia, aunque se creen muchos
 * AFNs parciales y se combinen entre si. Asi cada Estado tiene un id
 * unico durante toda la ejecucion (sin colisiones al exportar a dot,
 * y simplifica la construccion de subconjuntos en afd.c). */
static int contadorEstadoId = 0;

int totalEstadosAFN(void) { return contadorEstadoId; }

Estado* crearEstado(void) {
    Estado *estado = (Estado*) malloc(sizeof(Estado));
    estado->id = contadorEstadoId++;
    estado->transiciones = NULL;
    return estado;
}

void agregarTransicionAFN(Estado *origen, char simbolo, Estado *destino) {
    Transicion *transicion = (Transicion*) malloc(sizeof(Transicion));
    transicion->simbolo = simbolo;
    transicion->destino = destino;
    transicion->siguiente = origen->transiciones;
    origen->transiciones = transicion;
}

static AFN* crearAFNVacio(void) {
    AFN *afn = (AFN*) malloc(sizeof(AFN));
    afn->cap = 8;
    afn->n = 0;
    afn->estados = (Estado**) malloc(sizeof(Estado*) * afn->cap);
    afn->inicial = afn->final = NULL;
    return afn;
}

static void afnAgregarEstado(AFN *afn, Estado *estado) {
    if (afn->n == afn->cap) {
        afn->cap *= 2;
        afn->estados = (Estado**) realloc(afn->estados, sizeof(Estado*) * afn->cap);
    }
    afn->estados[afn->n++] = estado;
}

/* --- casos base --- */

AFN* afnSimbolo(char c) {
    AFN *afn = crearAFNVacio();
    Estado *inicial = crearEstado();
    Estado *final = crearEstado();
    agregarTransicionAFN(inicial, c, final);
    afnAgregarEstado(afn, inicial);
    afnAgregarEstado(afn, final);
    afn->inicial = inicial;
    afn->final = final;
    return afn;
}

AFN* afnEpsilonLang(void) {
    AFN *afn = crearAFNVacio();
    Estado *inicial = crearEstado();
    Estado *final = crearEstado();
    agregarTransicionAFN(inicial, 'E', final);
    afnAgregarEstado(afn, inicial);
    afnAgregarEstado(afn, final);
    afn->inicial = inicial;
    afn->final = final;
    return afn;
}

/* --- operaciones --- */

AFN* afnUnion(AFN *a, AFN *b) {
    AFN *afn = crearAFNVacio();
    Estado *inicial = crearEstado();
    Estado *final = crearEstado();

    agregarTransicionAFN(inicial, 'E', a->inicial);
    agregarTransicionAFN(inicial, 'E', b->inicial);
    agregarTransicionAFN(a->final, 'E', final);
    agregarTransicionAFN(b->final, 'E', final);

    afnAgregarEstado(afn, inicial);
    for (int i = 0; i < a->n; i++) afnAgregarEstado(afn, a->estados[i]);
    for (int i = 0; i < b->n; i++) afnAgregarEstado(afn, b->estados[i]);
    afnAgregarEstado(afn, final);

    afn->inicial = inicial;
    afn->final = final;

    /* Solo se liberan los contenedores a y b; sus estados ya quedaron
     * incorporados al nuevo afn. */
    free(a->estados); free(a);
    free(b->estados); free(b);
    return afn;
}

AFN* afnConcatenacion(AFN *a, AFN *b) {
    AFN *afn = crearAFNVacio();

    agregarTransicionAFN(a->final, 'E', b->inicial);

    for (int i = 0; i < a->n; i++) afnAgregarEstado(afn, a->estados[i]);
    for (int i = 0; i < b->n; i++) afnAgregarEstado(afn, b->estados[i]);

    afn->inicial = a->inicial;
    afn->final = b->final;

    free(a->estados); free(a);
    free(b->estados); free(b);
    return afn;
}

AFN* afnClausura(AFN *a) {
    AFN *afn = crearAFNVacio();
    Estado *inicial = crearEstado();
    Estado *final = crearEstado();

    agregarTransicionAFN(inicial, 'E', a->inicial);
    agregarTransicionAFN(inicial, 'E', final);
    agregarTransicionAFN(a->final, 'E', a->inicial);
    agregarTransicionAFN(a->final, 'E', final);

    afnAgregarEstado(afn, inicial);
    for (int i = 0; i < a->n; i++) afnAgregarEstado(afn, a->estados[i]);
    afnAgregarEstado(afn, final);

    afn->inicial = inicial;
    afn->final = final;

    free(a->estados); free(a);
    return afn;
}

/* --- algoritmo de Thompson --- */

AFN* thompson(Nodo *arbol) {
    switch (arbol->tipo) {
        case NODE_CHAR:
            return afnSimbolo(arbol->simbolo);
        case NODE_EPSILON:
            return afnEpsilonLang();
        case NODE_UNION: {
            AFN *afnIzq = thompson(arbol->izq);
            AFN *afnDer = thompson(arbol->der);
            return afnUnion(afnIzq, afnDer);
        }
        case NODE_CONCAT: {
            AFN *afnIzq = thompson(arbol->izq);
            AFN *afnDer = thompson(arbol->der);
            return afnConcatenacion(afnIzq, afnDer);
        }
        case NODE_STAR: {
            AFN *afnHijo = thompson(arbol->izq);
            return afnClausura(afnHijo);
        }
    }
    return NULL;
}

/* --- salida en formato dot --- */

static void imprimirAFNDotAux(Estado *estado, int *visitado, FILE *f) {
    if (visitado[estado->id]) return;
    visitado[estado->id] = 1;

    for (Transicion *t = estado->transiciones; t; t = t->siguiente) {
        fprintf(f, "q%d->q%d [label=\"%c\"];\n", estado->id, t->destino->id, t->simbolo);
    }
    for (Transicion *t = estado->transiciones; t; t = t->siguiente) {
        imprimirAFNDotAux(t->destino, visitado, f);
    }
}

void imprimirAFNDot(AFN *afn, FILE *f) {
    fprintf(f, "digraph{\n");
    fprintf(f, "inic[shape=point];\n");
    fprintf(f, "inic->q%d;\n", afn->inicial->id);

    int total = totalEstadosAFN();
    int *visitado = (int*) calloc((size_t) total, sizeof(int));
    imprimirAFNDotAux(afn->inicial, visitado, f);
    free(visitado);

    fprintf(f, "q%d[shape=doublecircle];\n", afn->final->id);
    fprintf(f, "}\n");
}
