#include "minigrep.h"
#include "regex_tree.h"
#include "parser.h"
#include "afn.h"
#include "afd.h"

/* Arbol de Sigma*, con Sigma = {a..z, 0..9}: (a|b|...|z|0|1|...|9)* */
static Nodo* construirSigmaStar(void) {
    Nodo *union_simbolos = NULL;

    for (char c = 'a'; c <= 'z'; c++) {
        Nodo *nodo = crearNodoChar(c);
        union_simbolos = union_simbolos ? crearNodoUnion(union_simbolos, nodo) : nodo;
    }
    for (char c = '0'; c <= '9'; c++) {
        Nodo *nodo = crearNodoChar(c);
        union_simbolos = crearNodoUnion(union_simbolos, nodo);
    }
    return crearNodoStar(union_simbolos);
}

/* Construye el automata de Sigma* . regex . Sigma* y verifica si 'linea'
 * es aceptada: si lo es, existe una subcadena de 'linea' que coincide
 * con la expresion regular. */
int minigrep(const char *regex, const char *linea) {
    Nodo *arbolRegex = parsearER(regex);
    if (!arbolRegex) return -1;

    Nodo *sigmaIzq = construirSigmaStar();
    Nodo *sigmaDer = construirSigmaStar();

    Nodo *arbolCompleto = crearNodoConcat(crearNodoConcat(sigmaIzq, arbolRegex), sigmaDer);

    AFN *afn = thompson(arbolCompleto);
    AFD *afd = afnAAfd(afn);

    int resultado = afdAcepta(afd, linea);

    liberarAFD(afd);
    return resultado;
}
