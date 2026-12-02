/* Archivo:   agenda.c
 *
 * Propósito: Implementar la lógica de la mini agenda con una lista
 *            enlazada simple de personas: insertar al final, eliminar
 *            por posición, obtener, contar, buscar y liberar.
 *
 * Compilar:  Se compila junto con main.c (ver main.c o el README).
 *
 * Notas:
 * 1.  Cada nodo se crea con malloc y se destruye con free. Todo nodo
 *     creado debe liberarse antes de terminar el programa
 *     (Lista_liberar).
 * 2.  La posición del primer nodo es 0, como en los arreglos.
 * 3.  Para recorrer la lista se usa un puntero "actual" que avanza
 *     con:  actual = actual->sig;  hasta llegar a NULL.
 * 4.  Este archivo NO usa raylib ni raygui.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "agenda.h"


/*-------------------------------------------------------------------
 * Función:      Persona_limpiar
 * Propósito:    Dejar todos los campos de la persona vacíos.
 * Args salida:  p: puntero a la persona
 */
void Persona_limpiar(Persona *p) {
   p->nombre[0]    = '\0';
   p->edad         = 0;
   p->telefono[0]  = '\0';
   p->direccion[0] = '\0';
}  /* Persona_limpiar */


/*-------------------------------------------------------------------
 * Función:      Persona_validar
 * Propósito:    Revisar que los datos de la persona sean correctos.
 * Args entrada: p:           puntero a la persona (solo lectura)
 *               tam_mensaje: tamaño del arreglo mensaje
 * Args salida:  mensaje:     explicación del error, o "" si no hay
 * Valor retorno: true si los datos son válidos, false si no
 */
bool Persona_validar(const Persona *p, char mensaje[], int tam_mensaje) {
   const char *error = "";

   if (strlen(p->nombre) == 0)
      error = "Error: el nombre es obligatorio";
   else if (p->edad <= 0 || p->edad > EDAD_MAXIMA)
      error = "Error: la edad debe estar entre 1 y 120";
   else if (!Es_telefono(p->telefono))
      error = "Error: el teléfono solo admite dígitos (6 a 15)";
   else if (strlen(p->direccion) == 0)
      error = "Error: la dirección es obligatoria";

   snprintf(mensaje, tam_mensaje, "%s", error);
   return strlen(error) == 0;
}  /* Persona_validar */


/*-------------------------------------------------------------------
 * Función:      Es_telefono
 * Propósito:    Verificar que un texto tenga solo dígitos y un largo
 *               entre 6 y 15 caracteres.
 * Args entrada: texto: cadena terminada en '\0'
 * Valor retorno: true si es un teléfono válido
 */
bool Es_telefono(const char *texto) {
   const char *c;
   int largo = 0;

   for (c = texto; *c != '\0'; c++) {
      if (*c < '0' || *c > '9') return false;
      largo++;
   }
   return largo >= 6 && largo <= 15;
}  /* Es_telefono */


/*-------------------------------------------------------------------
 * Función:      Lista_insertar_final
 * Propósito:    Crear un nodo con una copia de la persona y colocarlo
 *               al final de la lista.
 * Args entrada: p:        persona que se copia en el nuevo nodo
 * Args ent/sal: cabeza_p: dirección del puntero cabeza (cambia si la
 *                         lista estaba vacía)
 * Valor retorno: true si se insertó, false si malloc falló
 */
bool Lista_insertar_final(Nodo **cabeza_p, const Persona *p) {
   Nodo *nuevo = malloc(sizeof(Nodo));
   Nodo *actual;

   if (nuevo == NULL) return false;
   nuevo->dato = *p;            /* Copia todos los campos */
   nuevo->sig  = NULL;          /* Será el último nodo   */

   if (*cabeza_p == NULL) {     /* Lista vacía: el nuevo es la cabeza */
      *cabeza_p = nuevo;
   } else {                     /* Buscar el último nodo */
      actual = *cabeza_p;
      while (actual->sig != NULL)
         actual = actual->sig;
      actual->sig = nuevo;
   }
   return true;
}  /* Lista_insertar_final */


/*-------------------------------------------------------------------
 * Función:      Lista_eliminar
 * Propósito:    Quitar de la lista el nodo de la posición indicada y
 *               liberar su memoria.
 * Args entrada: posicion: 0 para el primer nodo, 1 para el segundo...
 * Args ent/sal: cabeza_p: dirección del puntero cabeza (cambia si se
 *                         elimina el primer nodo)
 * Valor retorno: true si se eliminó, false si la posición no existe
 * Notas:        "anterior" apunta al nodo que está antes de "actual"
 *               para poder saltar el nodo eliminado.
 */
bool Lista_eliminar(Nodo **cabeza_p, int posicion) {
   Nodo *actual   = *cabeza_p;
   Nodo *anterior = NULL;
   int   i = 0;

   if (posicion < 0) return false;
   while (actual != NULL && i < posicion) {
      anterior = actual;
      actual   = actual->sig;
      i++;
   }
   if (actual == NULL) return false;       /* Posición fuera de la lista */

   if (anterior == NULL)                   /* Se elimina la cabeza */
      *cabeza_p = actual->sig;
   else
      anterior->sig = actual->sig;
   free(actual);
   return true;
}  /* Lista_eliminar */


/*-------------------------------------------------------------------
 * Función:      Lista_obtener
 * Propósito:    Dar acceso a la persona guardada en una posición.
 * Args entrada: cabeza:   primer nodo de la lista
 *               posicion: 0, 1, 2...
 * Valor retorno: puntero a la persona dentro del nodo, o NULL si la
 *               posición no existe
 * Notas:        Como se devuelve un puntero, quien llama puede
 *               modificar la persona directamente en la lista.
 */
Persona *Lista_obtener(Nodo *cabeza, int posicion) {
   Nodo *actual = cabeza;
   int   i = 0;

   if (posicion < 0) return NULL;
   while (actual != NULL && i < posicion) {
      actual = actual->sig;
      i++;
   }
   if (actual == NULL) return NULL;
   return &actual->dato;
}  /* Lista_obtener */


/*-------------------------------------------------------------------
 * Función:      Lista_contar
 * Propósito:    Contar los nodos de la lista.
 * Args entrada: cabeza: primer nodo de la lista
 * Valor retorno: número de nodos (0 si la lista está vacía)
 */
int Lista_contar(Nodo *cabeza) {
   Nodo *actual;
   int   cantidad = 0;

   for (actual = cabeza; actual != NULL; actual = actual->sig)
      cantidad++;
   return cantidad;
}  /* Lista_contar */


/*-------------------------------------------------------------------
 * Función:      Lista_buscar
 * Propósito:    Buscar la primera persona cuyo nombre contiene un texto.
 * Args entrada: cabeza: primer nodo de la lista
 *               texto:  parte del nombre que se busca
 * Valor retorno: posición de la persona encontrada, o -1 si no existe
 * Notas:        strstr distingue mayúsculas de minúsculas.
 */
int Lista_buscar(Nodo *cabeza, const char *texto) {
   Nodo *actual;
   int   posicion = 0;

   if (strlen(texto) == 0) return -1;
   for (actual = cabeza; actual != NULL; actual = actual->sig) {
      if (strstr(actual->dato.nombre, texto) != NULL)
         return posicion;
      posicion++;
   }
   return -1;
}  /* Lista_buscar */


/*-------------------------------------------------------------------
 * Función:      Lista_nombres
 * Propósito:    Llenar un arreglo con punteros a los nombres de la
 *               lista. raygui (GuiListViewEx) necesita ese arreglo para
 *               mostrar los elementos.
 * Args entrada: cabeza: primer nodo de la lista
 *               max:    capacidad del arreglo nombres
 * Args salida:  nombres: nombres[i] apunta al nombre del nodo i
 * Valor retorno: cuántos punteros se guardaron
 * Notas:        No se copian los textos, solo sus direcciones.
 */
int Lista_nombres(Nodo *cabeza, const char *nombres[], int max) {
   Nodo *actual;
   int   i = 0;

   for (actual = cabeza; actual != NULL && i < max; actual = actual->sig) {
      nombres[i] = actual->dato.nombre;
      i++;
   }
   return i;
}  /* Lista_nombres */


/*-------------------------------------------------------------------
 * Función:      Lista_liberar
 * Propósito:    Liberar todos los nodos y dejar la lista vacía.
 * Args ent/sal: cabeza_p: dirección del puntero cabeza (queda en NULL)
 * Notas:        Se guarda el siguiente nodo ANTES de liberar el actual,
 *               porque después de free(actual) no se puede usar
 *               actual->sig.
 */
void Lista_liberar(Nodo **cabeza_p) {
   Nodo *actual = *cabeza_p;
   Nodo *siguiente;

   while (actual != NULL) {
      siguiente = actual->sig;
      free(actual);
      actual = siguiente;
   }
   *cabeza_p = NULL;
}  /* Lista_liberar */
