#ifndef MINIGREP_H
#define MINIGREP_H

/* Busca si 'regex' coincide con alguna subcadena de 'linea'.
 * Retorna 1 si hay coincidencia, 0 si no hay, -1 si 'regex' es invalida. */
int minigrep(const char *regex, const char *linea);

#endif
