# Taller AyL - Algoritmo de Thompson (Teoría de la Computación, 2026)

## Compilar y ejecutar

```bash
make
./thompson
```

Para generar imágenes a partir de los `.dot` (necesita graphviz instalado):

```bash
dot -Tpng arbol.dot -o arbol.png
dot -Tpng afn.dot   -o afn.png
dot -Tpng afd.dot   -o afd.png
```

## Estructura de archivos

| Archivo               | Contenido                                                              |
|------------------------|-------------------------------------------------------------------------|
| `regex_tree.h/.c`      | Árbol binario de expresiones regulares + salida en formato dot (puntos 1 y 2) |
| `parser.h/.c`          | Parser LL(1) modificado a partir de `parserLL1-ER.c` (punto 6)         |
| `afn.h/.c`             | Estructura de AFN, operaciones entre autómatas y algoritmo de Thompson (puntos 3 y 4) |
| `afd.h/.c`             | Construcción de subconjuntos (AFN→AFD) y aceptación iterativa (puntos 5 y 7) |
| `minigrep.h/.c`        | Implementación de minigrep vía Σ\*.e.Σ\* (punto 8)                     |
| `main.c`               | Menú interactivo que integra todos los módulos anteriores             |

## Mapeo con la consigna

1. **Árbol binario de ER** → `regex_tree.h/.c` (tipos `NODE_CHAR`, `NODE_UNION`, `NODE_CONCAT`, `NODE_STAR`, `NODE_EPSILON`).
2. **Salida del árbol en dot** → `imprimirArbolDot()`.
3. **AFN + dot + unión/concatenación/clausura** → `afn.h/.c`:
   - `imprimirAFNDot()` (3a)
   - `afnUnion()` (3b)
   - `afnConcatenacion()` (3c)
   - `afnClausura()` (3d)
4. **Thompson (árbol → AFN)** → `thompson()` en `afn.c`, que reutiliza las mismas funciones del punto 3.
5. **AFN → AFD (subconjuntos)** → `afnAAfd()` en `afd.c`.
6. **Parser modificado que devuelve el árbol** → `parser.c` (mismas reglas que `parserLL1-ER.c`, alfabeto extendido a `a-z,0-9`).
7. **Aceptación iterativa sobre AFD** → `afdAcepta()` en `afd.c`.
8. **Minigrep** → `minigrep.c`, construye Σ\*.e.Σ\*.
