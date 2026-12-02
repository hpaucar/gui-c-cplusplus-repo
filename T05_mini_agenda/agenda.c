/* Archivo:   agenda.c
 *
 * Propósito: Implementar la lógica de la mini agenda: funciones sobre
 *            una persona (por valor) y una lista enlazada simple de
 *            personas (con punteros): insertar al final, eliminar,
 *            obtener, actualizar, contar, buscar y liberar.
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

const char MENSAJES_VALIDACION[][TAM_MENSAJE] = {
   "Datos válidos",
   "Error: el nombre es obligatorio",
   "Error: la edad debe estar entre 1 y 120",
   "Error: el teléfono solo admite dígitos (6 a 15)",
   "Error: la dirección es obligatoria"
};


/*===================================================================
 * PERSONA: argumentos y resultados por valor
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Persona_vacia
 * Propósito:    Crear una persona con todos los campos vacíos.
 * Valor retorno: la persona vacía
 */
Persona Persona_vacia(void) {
   Persona p;

   p.nombre[0]    = '\0';
   p.edad         = 0;
   p.telefono[0]  = '\0';
   p.direccion[0] = '\0';
   return p;
}  /* Persona_vacia */


/*-------------------------------------------------------------------
 * Función:      Persona_crear
 * Propósito:    Crear una persona con los datos indicados.
 * Args entrada: nombre, edad, telefono, direccion
 * Valor retorno: la persona creada
 * Notas:        snprintf copia el texto sin pasarse del tamaño del
 *               arreglo destino.
 */
Persona Persona_crear(const char nombre[], int edad, const char telefono[],
                      const char direccion[]) {
   Persona p;

   snprintf(p.nombre,    TAM_NOMBRE,    "%s", nombre);
   p.edad = edad;
   snprintf(p.telefono,  TAM_TELEFONO,  "%s", telefono);
   snprintf(p.direccion, TAM_DIRECCION, "%s", direccion);
   return p;
}  /* Persona_crear */


/*-------------------------------------------------------------------
 * Función:      Persona_validar
 * Propósito:    Revisar que los datos de la persona sean correctos.
 * Args entrada: p: copia de la persona
 * Valor retorno: VALIDA, o el código del primer error encontrado
 */
int Persona_validar(Persona p) {
   if (strlen(p.nombre) == 0)                return ERROR_NOMBRE;
   if (p.edad <= 0 || p.edad > EDAD_MAXIMA)  return ERROR_EDAD;
   if (!Es_telefono(p.telefono))             return ERROR_TELEFONO;
   if (strlen(p.direccion) == 0)             return ERROR_DIRECCION;
   return VALIDA;
}  /* Persona_validar */


/*-------------------------------------------------------------------
 * Función:      Es_telefono
 * Propósito:    Verificar que un texto tenga solo dígitos y un largo
 *               entre 6 y 15 caracteres.
 * Args entrada: texto: cadena terminada en '\0'
 * Valor retorno: true si es un teléfono válido
 */
bool Es_telefono(const char texto[]) {
   int i = 0;

   while (texto[i] != '\0') {
      if (texto[i] < '0' || texto[i] > '9') return false;
      i++;
   }
   return i >= 6 && i <= 15;     /* i es el largo de la cadena */
}  /* Es_telefono */


/*===================================================================
 * LISTA ENLAZADA SIMPLE: aquí se usan punteros
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Lista_insertar_final
 * Propósito:    Crear un nodo con la persona y colocarlo al final de
 *               la lista.
 * Args entrada: p:        persona que se guarda en el nuevo nodo
 * Args ent/sal: cabeza_p: dirección del puntero cabeza (cambia si la
 *                         lista estaba vacía)
 * Valor retorno: true si se insertó, false si malloc falló
 */
bool Lista_insertar_final(Nodo **cabeza_p, Persona p) {
   Nodo *nuevo = malloc(sizeof(Nodo));
   Nodo *actual;

   if (nuevo == NULL) return false;
   nuevo->dato = p;             /* Copia todos los campos */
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


/*-------------------------------------------------------------------
 * Función:      Lista_obtener
 * Propósito:    Devolver una copia de la persona de una posición.
 * Args entrada: cabeza:   primer nodo de la lista
 *               posicion: 0, 1, 2...
 * Valor retorno: copia de la persona, o una persona vacía si la
 *               posición no existe
 */
Persona Lista_obtener(Nodo *cabeza, int posicion) {
   Nodo *actual = cabeza;
   int   i = 0;

   if (posicion < 0) return Persona_vacia();
   while (actual != NULL && i < posicion) {
      actual = actual->sig;
      i++;
   }
   if (actual == NULL) return Persona_vacia();
   return actual->dato;
}  /* Lista_obtener */


/*-------------------------------------------------------------------
 * Función:      Lista_actualizar
 * Propósito:    Reemplazar los datos de la persona de una posición.
 * Args entrada: cabeza:   primer nodo de la lista
 *               posicion: 0, 1, 2...
 *               p:        nuevos datos
 * Valor retorno: true si se actualizó, false si la posición no existe
 * Notas:        La cabeza no cambia, por eso basta con "Nodo *". Lo
 *               que cambia es el dato DENTRO del nodo.
 */
bool Lista_actualizar(Nodo *cabeza, int posicion, Persona p) {
   Nodo *actual = cabeza;
   int   i = 0;

   if (posicion < 0) return false;
   while (actual != NULL && i < posicion) {
      actual = actual->sig;
      i++;
   }
   if (actual == NULL) return false;
   actual->dato = p;
   return true;
}  /* Lista_actualizar */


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
int Lista_buscar(Nodo *cabeza, const char texto[]) {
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
