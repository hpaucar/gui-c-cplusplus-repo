/* Archivo:   agenda.h
 *
 * Propósito: Declarar los tipos y funciones de la lógica de la mini
 *            agenda: el struct Persona, el nodo de la lista enlazada
 *            simple y las operaciones sobre la lista.
 *
 * Compilar:  Este archivo no se compila solo. Lo incluyen agenda.c y
 *            main.c con:  #include "agenda.h"
 *
 * Notas:
 * 1.  La lista enlazada simple se representa con un puntero al primer
 *     nodo (la "cabeza"). Una lista vacía es un puntero NULL:
 *
 *        cabeza -> [Persona|sig] -> [Persona|sig] -> [Persona|sig] -> NULL
 *
 * 2.  Las funciones que pueden CAMBIAR la cabeza (insertar en una lista
 *     vacía, eliminar el primer nodo, liberar) reciben "Nodo **cabeza_p",
 *     es decir, la dirección del puntero cabeza. Las que solo recorren
 *     la lista reciben "Nodo *cabeza".
 * 3.  Este archivo NO usa raylib ni raygui: la lógica de la agenda es
 *     independiente de la interfaz gráfica.
 * 4.  Los #ifndef / #define / #endif evitan que el archivo se incluya
 *     dos veces en el mismo .c.
 */
#ifndef AGENDA_H
#define AGENDA_H

#include <stdbool.h>

#define TAM_NOMBRE     50
#define TAM_TELEFONO   16
#define TAM_DIRECCION  80
#define EDAD_MAXIMA    120

typedef struct {
   char nombre[TAM_NOMBRE];
   int  edad;
   char telefono[TAM_TELEFONO];
   char direccion[TAM_DIRECCION];
} Persona;

typedef struct Nodo {
   Persona      dato;   /* Datos de una persona            */
   struct Nodo *sig;    /* Siguiente nodo, o NULL si es el último */
} Nodo;

/* Funciones sobre una persona */
void     Persona_limpiar(Persona *p);
bool     Persona_validar(const Persona *p, char mensaje[], int tam_mensaje);
bool     Es_telefono(const char *texto);

/* Funciones sobre la lista enlazada simple */
bool     Lista_insertar_final(Nodo **cabeza_p, const Persona *p);
bool     Lista_eliminar(Nodo **cabeza_p, int posicion);
Persona *Lista_obtener(Nodo *cabeza, int posicion);
int      Lista_contar(Nodo *cabeza);
int      Lista_buscar(Nodo *cabeza, const char *texto);
int      Lista_nombres(Nodo *cabeza, const char *nombres[], int max);
void     Lista_liberar(Nodo **cabeza_p);

#endif
