#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "regex_tree.h"
#include "parser.h"
#include "afn.h"
#include "afd.h"
#include "minigrep.h"

static void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { /* descartar */ }
}

int main(void) {
    int opcion = -1;
    char buffer[256];

    Nodo *arbol = NULL;
    AFN *afn = NULL;
    AFD *afd = NULL;

    do {
        printf("\n=== Algoritmo de Thompson ===\n");
        printf("1. Ingresar expresion regular y construir el arbol\n");
        printf("2. Exportar arbol a arbol.dot\n");
        printf("3. Construir AFN (Thompson) a partir del arbol\n");
        printf("4. Exportar AFN a afn.dot\n");
        printf("5. Convertir AFN a AFD (construccion de subconjuntos)\n");
        printf("6. Exportar AFD a afd.dot\n");
        printf("7. Verificar si una cadena es aceptada por el AFD\n");
        printf("8. Minigrep (buscar coincidencia de una ER en una linea)\n");
        printf("0. Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &opcion) != 1) {
            limpiarBuffer();
            continue;
        }
        limpiarBuffer();

        switch (opcion) {
            case 1: {
                printf("Ingrese expresion regular (alfabeto a-z,0-9 ; ops | . * ( ) ): ");
                if (scanf("%63s", buffer) != 1) break;
                limpiarBuffer();

                Nodo *nuevoArbol = parsearER(buffer);
                if (nuevoArbol) {
                    arbol = nuevoArbol;
                    afn = NULL; /* invalida derivados anteriores */
                    afd = NULL;
                    printf("OK: expresion regular valida. Arbol construido.\n");
                } else {
                    printf("ERROR: expresion regular invalida (no respeta la gramatica).\n");
                }
                break;
            }
            case 2: {
                if (!arbol) { printf("Primero debe construir el arbol (opcion 1).\n"); break; }
                FILE *f = fopen("arbol.dot", "w");
                if (!f) { printf("No se pudo crear arbol.dot\n"); break; }
                imprimirArbolDot(arbol, f);
                fclose(f);
                printf("Arbol exportado a arbol.dot\n");
                printf("--- contenido (arbol.dot) ---\n");
                imprimirArbolDot(arbol, stdout);
                printf("------------------------------\n");
                break;
            }
            case 3: {
                if (!arbol) { printf("Primero debe construir el arbol (opcion 1).\n"); break; }
                afn = thompson(arbol);
                afd = NULL;
                printf("AFN construido mediante el algoritmo de Thompson.\n");
                break;
            }
            case 4: {
                if (!afn) { printf("Primero debe construir el AFN (opcion 3).\n"); break; }
                FILE *f = fopen("afn.dot", "w");
                if (!f) { printf("No se pudo crear afn.dot\n"); break; }
                imprimirAFNDot(afn, f);
                fclose(f);
                printf("AFN exportado a afn.dot\n");
                printf("--- contenido (afn.dot) ---\n");
                imprimirAFNDot(afn, stdout);
                printf("----------------------------\n");
                break;
            }
            case 5: {
                if (!afn) { printf("Primero debe construir el AFN (opcion 3).\n"); break; }
                afd = afnAAfd(afn);
                printf("AFD construido por subconjuntos (%d estados).\n", afd->nEstados);
                break;
            }
            case 6: {
                if (!afd) { printf("Primero debe construir el AFD (opcion 5).\n"); break; }
                FILE *f = fopen("afd.dot", "w");
                if (!f) { printf("No se pudo crear afd.dot\n"); break; }
                imprimirAFDDot(afd, f);
                fclose(f);
                printf("AFD exportado a afd.dot\n");
                printf("--- contenido (afd.dot) ---\n");
                imprimirAFDDot(afd, stdout);
                printf("----------------------------\n");
                break;
            }
            case 7: {
                if (!afd) { printf("Primero debe construir el AFD (opcion 5).\n"); break; }
                printf("Ingrese cadena a verificar: ");
                if (scanf("%255s", buffer) != 1) break;
                limpiarBuffer();
                printf("%s\n", afdAcepta(afd, buffer) ? "ACEPTADA" : "RECHAZADA");
                break;
            }
            case 8: {
                char regex[64], linea[256];
                printf("Ingrese expresion regular: ");
                if (scanf("%63s", regex) != 1) break;
                limpiarBuffer();
                printf("Ingrese linea de texto: ");
                if (!fgets(linea, sizeof(linea), stdin)) break;
                linea[strcspn(linea, "\n")] = '\0';

                int resultado = minigrep(regex, linea);
                if (resultado == 1)       printf("COINCIDENCIA ENCONTRADA\n");
                else if (resultado == 0)  printf("SIN COINCIDENCIA\n");
                else                      printf("ERROR: expresion regular invalida\n");
                break;
            }
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }
    } while (opcion != 0);

    return 0;
}
