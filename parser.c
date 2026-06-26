#include <stdio.h>
#include "parser.h"

/* Gramatica:
 *
 *   E  -> T E'
 *   E' -> '|' T E'
 *   E' -> $
 *   T  -> F T'
 *   T' -> '.' F T'
 *   T' -> $
 *   F  -> P F'
 *   F' -> '*' F'
 *   F' -> $
 *   P  -> '(' E ')'
 *   P  -> simbolo del alfabeto {a..z, 0..9}
 *
 * Cada funcion imprime la regla que aplica (traza de derivacion) y
 * construye el Nodo del arbol correspondiente. E', T' y F' reciben el
 * subarbol ya construido a su izquierda para mantener la asociatividad
 * izquierda de | y de . sin recursion por izquierda.
 */

static const char *cursor;

static int esSimbolo(char c) {
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

static Nodo* E(void);
static Nodo* Edash(Nodo *izq);
static Nodo* T(void);
static Nodo* Tdash(Nodo *izq);
static Nodo* F(void);
static Nodo* Fdash(Nodo *izq);
static Nodo* P(void);

/* E -> T E' */
static Nodo* E(void) {
    if (esSimbolo(*cursor) || *cursor == '(') {
        printf("%-16s E -> T E'\n", cursor);
        Nodo *t = T();
        if (!t) return NULL;
        return Edash(t);
    }
    return NULL;
}

/* E' -> '|' T E'  |  $ */
static Nodo* Edash(Nodo *izq) {
    if (*cursor == '|') {
        printf("%-16s E' -> | T E'\n", cursor);
        cursor++;
        Nodo *t = T();
        if (!t) return NULL;
        Nodo *n = crearNodoUnion(izq, t);
        return Edash(n);
    } else if (*cursor == ')' || *cursor == '\0') {
        printf("%-16s E' -> $\n", cursor);
        return izq;
    }
    return NULL;
}

/* T -> F T' */
static Nodo* T(void) {
    if (esSimbolo(*cursor) || *cursor == '(') {
        printf("%-16s T -> F T'\n", cursor);
        Nodo *f = F();
        if (!f) return NULL;
        return Tdash(f);
    }
    return NULL;
}

/* T' -> '.' F T'  |  $ */
static Nodo* Tdash(Nodo *izq) {
    if (*cursor == '.') {
        printf("%-16s T' -> . F T'\n", cursor);
        cursor++;
        Nodo *f = F();
        if (!f) return NULL;
        Nodo *n = crearNodoConcat(izq, f);
        return Tdash(n);
    } else if (*cursor == '|' || *cursor == ')' || *cursor == '\0') {
        printf("%-16s T' -> $\n", cursor);
        return izq;
    }
    return NULL;
}

/* F -> P F' */
static Nodo* F(void) {
    if (esSimbolo(*cursor) || *cursor == '(') {
        printf("%-16s F -> P F'\n", cursor);
        Nodo *p = P();
        if (!p) return NULL;
        return Fdash(p);
    }
    return NULL;
}

/* F' -> '*' F'  |  $ */
static Nodo* Fdash(Nodo *izq) {
    if (*cursor == '*') {
        printf("%-16s F' -> * F'\n", cursor);
        cursor++;
        Nodo *n = crearNodoStar(izq);
        return Fdash(n);
    } else if (*cursor == '|' || *cursor == '.' || *cursor == ')' || *cursor == '\0') {
        printf("%-16s F' -> $\n", cursor);
        return izq;
    }
    return NULL;
}

/* P -> '(' E ')'  |  simbolo */
static Nodo* P(void) {
    if (*cursor == '(') {
        printf("%-16s P -> ( E )\n", cursor);
        cursor++;
        Nodo *e = E();
        if (!e) return NULL;
        if (*cursor == ')') {
            cursor++;
            return e;
        }
        return NULL;
    } else if (esSimbolo(*cursor)) {
        printf("%-16s P -> %c\n", cursor, *cursor);
        char c = *cursor;
        cursor++;
        return crearNodoChar(c);
    }
    return NULL;
}

Nodo* parsearER(const char *expr) {
    printf("\nEntrada           Accion\n");
    printf("--------------------------------\n");
    cursor = expr;
    Nodo *raiz = E();
    printf("--------------------------------\n");
    if (raiz != NULL && *cursor == '\0') {
        return raiz;
    }
    return NULL;
}
