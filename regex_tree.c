#include <stdlib.h>
#include "regex_tree.h"

static int contadorNodoId = 0;

static Nodo* crearNodoBase(TipoNodo tipo, char simbolo, Nodo *izq, Nodo *der) {
    Nodo *nodo = (Nodo*) malloc(sizeof(Nodo));
    nodo->tipo = tipo;
    nodo->simbolo = simbolo;
    nodo->izq = izq;
    nodo->der = der;
    nodo->id = contadorNodoId++;
    return nodo;
}

Nodo* crearNodoChar(char c)                 { return crearNodoBase(NODE_CHAR, c, NULL, NULL); }
Nodo* crearNodoEpsilon(void)                { return crearNodoBase(NODE_EPSILON, 'E', NULL, NULL); }
Nodo* crearNodoUnion(Nodo *izq, Nodo *der)  { return crearNodoBase(NODE_UNION, '|', izq, der); }
Nodo* crearNodoConcat(Nodo *izq, Nodo *der) { return crearNodoBase(NODE_CONCAT, '.', izq, der); }
Nodo* crearNodoStar(Nodo *hijo)             { return crearNodoBase(NODE_STAR, '*', hijo, NULL); }

static char etiquetaDe(Nodo *nodo) {
    switch (nodo->tipo) {
        case NODE_CHAR:    return nodo->simbolo;
        case NODE_EPSILON: return 'E';
        case NODE_UNION:   return '|';
        case NODE_CONCAT:  return '.';
        case NODE_STAR:    return '*';
        default:           return '?';
    }
}

/* Pre-orden: imprime el nodo, despues las aristas a sus hijos, y recien
 * ahi desciende recursivamente. */
static void imprimirNodoDot(Nodo *nodo, FILE *f) {
    fprintf(f, "N%d[label=\"%c\"];\n", nodo->id, etiquetaDe(nodo));

    if (nodo->izq) fprintf(f, "N%d -> N%d\n", nodo->id, nodo->izq->id);
    if (nodo->der) fprintf(f, "N%d -> N%d\n", nodo->id, nodo->der->id);

    if (nodo->izq) imprimirNodoDot(nodo->izq, f);
    if (nodo->der) imprimirNodoDot(nodo->der, f);
}

void imprimirArbolDot(Nodo *raiz, FILE *f) {
    fprintf(f, "digraph{\n");
    imprimirNodoDot(raiz, f);
    fprintf(f, "}\n");
}

void liberarArbol(Nodo *raiz) {
    if (!raiz) return;
    liberarArbol(raiz->izq);
    liberarArbol(raiz->der);
    free(raiz);
}
