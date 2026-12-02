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
 * 1.  Los PUNTEROS se usan solo en la lista enlazada (funciones
 *     Lista_...). Las funciones de Persona reciben y devuelven valores,
 *     como en los tutoriales T01 a T04.
 * 2.  La lista enlazada simple se representa con un puntero al primer
 *     nodo (la "cabeza"). Una lista vacía es un puntero NULL:
 *
 *        cabeza -> [Persona|sig] -> [Persona|sig] -> [Persona|sig] -> NULL
 *
 * 3.  Las funciones que pueden CAMBIAR la cabeza (insertar en una lista
 *     vacía, eliminar el primer nodo, liberar) reciben "Nodo **cabeza_p",
 *     es decir, la dirección del puntero cabeza. Las que solo recorren
 *     la lista reciben "Nodo *cabeza".
 * 4.  Este archivo NO usa raylib ni raygui: la lógica de la agenda es
 *     independiente de la interfaz gráfica.
 * 5.  Los #ifndef / #define / #endif evitan que el archivo se incluya
 *     dos veces en el mismo .c.
 */
#ifndef AGENDA_H
#define AGENDA_H

#include <stdbool.h>

#define TAM_NOMBRE     50
#define TAM_TELEFONO   16
#define TAM_DIRECCION  80
#define TAM_MENSAJE    64
#define EDAD_MAXIMA    120

typedef struct {
   char nombre[TAM_NOMBRE];
   int  edad;
   char telefono[TAM_TELEFONO];
   char direccion[TAM_DIRECCION];
} Persona;

typedef struct Nodo {
   Persona      dato;   /* Datos de una persona                   */
   struct Nodo *sig;    /* Siguiente nodo, o NULL si es el último */
} Nodo;

/* Resultados de Persona_validar (posiciones de MENSAJES_VALIDACION) */
enum { VALIDA, ERROR_NOMBRE, ERROR_EDAD, ERROR_TELEFONO, ERROR_DIRECCION };
extern const char MENSAJES_VALIDACION[][TAM_MENSAJE];

/* Funciones sobre una persona: solo valores */
Persona Persona_vacia(void);
Persona Persona_crear(const char nombre[], int edad, const char telefono[],
                      const char direccion[]);
int     Persona_validar(Persona p);
bool    Es_telefono(const char texto[]);

/* Funciones sobre la lista enlazada simple: punteros */
bool    Lista_insertar_final(Nodo **cabeza_p, Persona p);
bool    Lista_eliminar(Nodo **cabeza_p, int posicion);
void    Lista_liberar(Nodo **cabeza_p);
Persona Lista_obtener(Nodo *cabeza, int posicion);
bool    Lista_actualizar(Nodo *cabeza, int posicion, Persona p);
int     Lista_contar(Nodo *cabeza);
int     Lista_buscar(Nodo *cabeza, const char texto[]);
int     Lista_nombres(Nodo *cabeza, const char *nombres[], int max);

#endif
