#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "afd.h"

/* Cada "estado del AFD" se representa como un conjunto de estados del AFN,
 * mediante un bitset indexado por posicion LOCAL dentro del AFN
 * (0..afn->n-1), no por el id global del Estado. Para traducir
 * id global -> indice local se usa un arreglo auxiliar (mapaGlobalLocal). */

typedef struct {
    int *pertenece;   /* bitset de tamaño afn->n */
    int n;
} Conjunto;

static AFN *afnGlobal;        /* AFN sobre el que se esta trabajando */
static int *mapaGlobalLocal;  /* id global de Estado -> indice local en afnGlobal->estados */

static Conjunto* crearConjunto(int n) {
    Conjunto *conjunto = (Conjunto*) malloc(sizeof(Conjunto));
    conjunto->pertenece = (int*) calloc((size_t) n, sizeof(int));
    conjunto->n = n;
    return conjunto;
}

static void liberarConjunto(Conjunto *conjunto) {
    free(conjunto->pertenece);
    free(conjunto);
}

static int conjuntoVacio(Conjunto *conjunto) {
    for (int i = 0; i < conjunto->n; i++) if (conjunto->pertenece[i]) return 0;
    return 1;
}

static int conjuntosIguales(Conjunto *a, Conjunto *b) {
    for (int i = 0; i < a->n; i++) if (a->pertenece[i] != b->pertenece[i]) return 0;
    return 1;
}

/* Expande el conjunto siguiendo todas las transiciones epsilon posibles,
 * hasta que no se agreguen mas estados. */
static void cierreEpsilon(Conjunto *conjunto) {
    int cambio = 1;
    while (cambio) {
        cambio = 0;
        for (int i = 0; i < conjunto->n; i++) {
            if (!conjunto->pertenece[i]) continue;
            Estado *estado = afnGlobal->estados[i];
            for (Transicion *t = estado->transiciones; t; t = t->siguiente) {
                if (t->simbolo == 'E') {
                    int destinoLocal = mapaGlobalLocal[t->destino->id];
                    if (!conjunto->pertenece[destinoLocal]) {
                        conjunto->pertenece[destinoLocal] = 1;
                        cambio = 1;
                    }
                }
            }
        }
    }
}

/* Estados alcanzables desde 'conjunto' consumiendo 'simbolo' (sin
 * aplicar todavia el cierre-epsilon). */
static Conjunto* mover(Conjunto *conjunto, char simbolo) {
    Conjunto *resultado = crearConjunto(conjunto->n);
    for (int i = 0; i < conjunto->n; i++) {
        if (!conjunto->pertenece[i]) continue;
        Estado *estado = afnGlobal->estados[i];
        for (Transicion *t = estado->transiciones; t; t = t->siguiente) {
            if (t->simbolo == simbolo) {
                int destinoLocal = mapaGlobalLocal[t->destino->id];
                resultado->pertenece[destinoLocal] = 1;
            }
        }
    }
    return resultado;
}

static void recolectarAlfabeto(AFN *afn, char *alfabeto, int *nSimbolos) {
    int presente[256];
    memset(presente, 0, sizeof(presente));
    for (int i = 0; i < afn->n; i++) {
        for (Transicion *t = afn->estados[i]->transiciones; t; t = t->siguiente) {
            if (t->simbolo != 'E') presente[(unsigned char) t->simbolo] = 1;
        }
    }
    int n = 0;
    for (int c = 0; c < 256; c++) if (presente[c]) alfabeto[n++] = (char) c;
    *nSimbolos = n;
}

static void asegurarCapacidad(AFD *afd, Conjunto ***conjuntos, int *capacidad, int necesario) {
    if (necesario > *capacidad) {
        while (*capacidad < necesario) *capacidad *= 2;
        *conjuntos = (Conjunto**) realloc(*conjuntos, sizeof(Conjunto*) * (size_t) (*capacidad));
        afd->esFinal = (int*) realloc(afd->esFinal, sizeof(int) * (size_t) (*capacidad));
        afd->delta = (int**) realloc(afd->delta, sizeof(int*) * (size_t) (*capacidad));
    }
}

AFD* afnAAfd(AFN *afn) {
    afnGlobal = afn;

    int totalEstados = totalEstadosAFN();
    mapaGlobalLocal = (int*) malloc(sizeof(int) * (size_t) totalEstados);
    for (int i = 0; i < totalEstados; i++) mapaGlobalLocal[i] = -1;
    for (int i = 0; i < afn->n; i++) mapaGlobalLocal[afn->estados[i]->id] = i;

    AFD *afd = (AFD*) malloc(sizeof(AFD));
    recolectarAlfabeto(afn, afd->alfabeto, &afd->nSimbolos);

    int capacidad = 16;
    Conjunto **conjuntos = (Conjunto**) malloc(sizeof(Conjunto*) * (size_t) capacidad);
    afd->esFinal = (int*) malloc(sizeof(int) * (size_t) capacidad);
    afd->delta = (int**) malloc(sizeof(int*) * (size_t) capacidad);
    afd->nEstados = 0;

    int inicialLocal = mapaGlobalLocal[afn->inicial->id];
    int finalLocal = mapaGlobalLocal[afn->final->id];

    Conjunto *conjuntoInicial = crearConjunto(afn->n);
    conjuntoInicial->pertenece[inicialLocal] = 1;
    cierreEpsilon(conjuntoInicial);

    conjuntos[0] = conjuntoInicial;
    afd->nEstados = 1;
    afd->inicial = 0;

    int procesado = 0;
    while (procesado < afd->nEstados) {
        Conjunto *actual = conjuntos[procesado];
        afd->esFinal[procesado] = actual->pertenece[finalLocal];
        afd->delta[procesado] = (int*) malloc(sizeof(int) * (size_t) afd->nSimbolos);

        for (int s = 0; s < afd->nSimbolos; s++) {
            char simbolo = afd->alfabeto[s];
            Conjunto *nuevo = mover(actual, simbolo);
            cierreEpsilon(nuevo);

            if (conjuntoVacio(nuevo)) {
                afd->delta[procesado][s] = -1;
                liberarConjunto(nuevo);
                continue;
            }

            int destino = -1;
            for (int j = 0; j < afd->nEstados; j++) {
                if (conjuntosIguales(nuevo, conjuntos[j])) { destino = j; break; }
            }

            if (destino == -1) {
                asegurarCapacidad(afd, &conjuntos, &capacidad, afd->nEstados + 1);
                conjuntos[afd->nEstados] = nuevo;
                destino = afd->nEstados;
                afd->nEstados++;
            } else {
                liberarConjunto(nuevo);
            }
            afd->delta[procesado][s] = destino;
        }
        procesado++;
    }

    for (int i = 0; i < afd->nEstados; i++) liberarConjunto(conjuntos[i]);
    free(conjuntos);
    free(mapaGlobalLocal);

    return afd;
}

int afdAcepta(AFD *afd, const char *cadena) {
    int estado = afd->inicial;
    for (const char *p = cadena; *p != '\0'; p++) {
        int indiceSimbolo = -1;
        for (int s = 0; s < afd->nSimbolos; s++) {
            if (afd->alfabeto[s] == *p) { indiceSimbolo = s; break; }
        }
        if (indiceSimbolo == -1) return 0;                  /* simbolo fuera del alfabeto -> rechaza */
        int siguiente = afd->delta[estado][indiceSimbolo];
        if (siguiente == -1) return 0;                       /* sin transicion definida -> rechaza */
        estado = siguiente;
    }
    return afd->esFinal[estado];
}

void imprimirAFDDot(AFD *afd, FILE *f) {
    fprintf(f, "digraph{\n");
    fprintf(f, "inic[shape=point];\n");
    fprintf(f, "inic->q%d;\n", afd->inicial);

    for (int i = 0; i < afd->nEstados; i++) {
        for (int s = 0; s < afd->nSimbolos; s++) {
            if (afd->delta[i][s] != -1) {
                fprintf(f, "q%d->q%d [label=\"%c\"];\n", i, afd->delta[i][s], afd->alfabeto[s]);
            }
        }
    }
    for (int i = 0; i < afd->nEstados; i++) {
        if (afd->esFinal[i]) fprintf(f, "q%d[shape=doublecircle];\n", i);
    }
    fprintf(f, "}\n");
}

void liberarAFD(AFD *afd) {
    for (int i = 0; i < afd->nEstados; i++) free(afd->delta[i]);
    free(afd->delta);
    free(afd->esFinal);
    free(afd);
}
