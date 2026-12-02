/* Archivo:   main.c
 *
 * Propósito: Interfaz gráfica de la mini agenda. Muestra la lista de
 *            contactos (GuiListViewEx), la ficha de la persona
 *            seleccionada y un formulario para agregar, editar y
 *            eliminar personas. Los datos se guardan en una lista
 *            enlazada simple (ver agenda.h y agenda.c).
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -std=c99 -I../lib -o mini_agenda main.c agenda.c \
 *                   -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
 *            Windows (PowerShell, raylib instalado en C:\raylib):
 *               gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o mini_agenda.exe `
 *                   main.c agenda.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./mini_agenda
 *            Windows: .\mini_agenda.exe
 *
 * Entrada:   Nombre, edad, teléfono y dirección de cada persona;
 *            clics en la lista y en los botones.
 * Salida:    La lista de contactos y la ficha de la persona elegida.
 *
 * Notas:
 * 1.  La lista vive en la variable "lista" de main (Nodo *). Al
 *     principio vale NULL: la agenda está vacía.
 * 2.  main.c solo se ocupa de la INTERFAZ. Toda operación sobre los
 *     datos se hace llamando a las funciones de agenda.c.
 * 3.  "Editar" copia la persona seleccionada al formulario.
 *     "Guardar cambios" escribe el formulario sobre esa persona usando
 *     el puntero que devuelve Lista_obtener.
 * 4.  La vista muestra hasta MAX_VISTA nombres; la lista enlazada no
 *     tiene ese límite.
 */
#include <stdbool.h>
#include <stdio.h>
#include "raylib.h"
#include "agenda.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define ANCHO_VENTANA 960
#define ALTO_VENTANA  540
#define TAM_MENSAJE   64
#define TAM_BUSQUEDA  TAM_NOMBRE
#define MAX_VISTA     200

/* Campos de texto que pueden estar en modo edición */
enum { SIN_CAMPO = -1, CAMPO_BUSQUEDA, CAMPO_NOMBRE, CAMPO_EDAD,
       CAMPO_TELEFONO, CAMPO_DIRECCION };

/* Prototipos */
void Cargar_ejemplos(Nodo **cabeza_p);
void Crear_persona(Persona *p, const char *nombre, int edad,
                   const char *telefono, const char *direccion);
void Dibujar_ficha(const Persona *p);
void Dibujar_formulario(Persona *borrador, int *campo_activo_p);
void Alternar_campo(int *campo_activo_p, int campo);
void Poner_mensaje(char mensaje[], const char *texto, bool *error_p, bool es_error);

/*-------------------------------------------------------------------*/
int main(void) {
   Nodo       *lista = NULL;             /* Lista enlazada vacía     */
   Persona     borrador;                 /* Datos del formulario     */
   Persona    *elegida;                  /* Persona seleccionada     */
   const char *nombres[MAX_VISTA];       /* Punteros para la vista   */
   int         cantidad;
   int         seleccion = -1;           /* -1: nada seleccionado    */
   int         scroll = 0, foco = -1;    /* Usados por GuiListViewEx */
   int         campo_activo = SIN_CAMPO;
   char        busqueda[TAM_BUSQUEDA] = "";
   char        mensaje[TAM_MENSAJE] = "Bienvenido a la mini agenda";
   bool        error = false;
   bool        confirmar_borrado = false;
   int         respuesta;

   InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "T05 - Mini agenda con lista enlazada");
   SetTargetFPS(60);
   GuiSetStyle(DEFAULT, TEXT_SIZE, 18);
   GuiSetStyle(LISTVIEW, LIST_ITEMS_HEIGHT, 30);

   Persona_limpiar(&borrador);
   Cargar_ejemplos(&lista);

   while (!WindowShouldClose()) {
      cantidad = Lista_nombres(lista, nombres, MAX_VISTA);
      elegida  = Lista_obtener(lista, seleccion);   /* NULL si no hay */

      BeginDrawing();
         ClearBackground(RAYWHITE);
         if (confirmar_borrado) GuiLock();   /* Bloquea todo menos el MessageBox */

         /* ---- Panel izquierdo: búsqueda y lista ---- */
         GuiGroupBox((Rectangle){ 20, 20, 300, 470 },
                     TextFormat("Contactos (%d)", Lista_contar(lista)));
         if (GuiTextBox((Rectangle){ 35, 40, 170, 32 }, busqueda, TAM_BUSQUEDA,
                        campo_activo == CAMPO_BUSQUEDA))
            Alternar_campo(&campo_activo, CAMPO_BUSQUEDA);
         if (GuiButton((Rectangle){ 215, 40, 90, 32 }, "Buscar")) {
            campo_activo = SIN_CAMPO;
            seleccion = Lista_buscar(lista, busqueda);
            if (seleccion >= 0) Poner_mensaje(mensaje, "Persona encontrada", &error, false);
            else                Poner_mensaje(mensaje, "No se encontró ese nombre", &error, true);
         }

         GuiListViewEx((Rectangle){ 35, 85, 270, 340 }, nombres, cantidad,
                       &scroll, &seleccion, &foco);

         if (GuiButton((Rectangle){ 35, 440, 130, 36 }, "Editar")) {
            if (elegida != NULL) {
               borrador = *elegida;               /* Copia al formulario */
               Poner_mensaje(mensaje, "Modifique los datos y pulse Guardar cambios",
                             &error, false);
            } else {
               Poner_mensaje(mensaje, "Seleccione una persona de la lista", &error, true);
            }
         }
         if (GuiButton((Rectangle){ 175, 440, 130, 36 }, "Eliminar")) {
            if (elegida != NULL) confirmar_borrado = true;
            else Poner_mensaje(mensaje, "Seleccione una persona de la lista", &error, true);
         }

         /* ---- Panel derecho: ficha y formulario ---- */
         Dibujar_ficha(elegida);
         Dibujar_formulario(&borrador, &campo_activo);

         if (GuiButton((Rectangle){ 360, 440, 170, 36 }, "Agregar")) {
            campo_activo = SIN_CAMPO;
            if (!Persona_validar(&borrador, mensaje, TAM_MENSAJE)) {
               error = true;
            } else if (Lista_insertar_final(&lista, &borrador)) {
               seleccion = Lista_contar(lista) - 1;   /* El nuevo es el último */
               Persona_limpiar(&borrador);
               Poner_mensaje(mensaje, "Persona agregada", &error, false);
            } else {
               Poner_mensaje(mensaje, "Error: no hay memoria", &error, true);
            }
         }
         if (GuiButton((Rectangle){ 545, 440, 200, 36 }, "Guardar cambios")) {
            campo_activo = SIN_CAMPO;
            if (elegida == NULL) {
               Poner_mensaje(mensaje, "Seleccione una persona de la lista", &error, true);
            } else if (Persona_validar(&borrador, mensaje, TAM_MENSAJE)) {
               *elegida = borrador;   /* Se escribe dentro del nodo */
               Poner_mensaje(mensaje, "Cambios guardados", &error, false);
            } else {
               error = true;
            }
         }
         if (GuiButton((Rectangle){ 760, 440, 170, 36 }, "Limpiar")) {
            campo_activo = SIN_CAMPO;
            Persona_limpiar(&borrador);
         }

         GuiUnlock();
         GuiStatusBar((Rectangle){ 0, ALTO_VENTANA - 36, ANCHO_VENTANA, 36 }, mensaje);
         if (error)
            DrawRectangle(0, ALTO_VENTANA - 36, 8, 36, RED);   /* Marca de error */

         /* ---- Confirmación para eliminar ---- */
         if (confirmar_borrado) {
            respuesta = GuiMessageBox((Rectangle){ 330, 180, 320, 160 }, "Eliminar",
                                      "¿Eliminar la persona seleccionada?", "Sí;No");
            if (respuesta == 1) {
               Lista_eliminar(&lista, seleccion);
               seleccion = -1;
               Poner_mensaje(mensaje, "Persona eliminada", &error, false);
            }
            if (respuesta >= 0) confirmar_borrado = false;
         }
      EndDrawing();
   }

   Lista_liberar(&lista);    /* Devolver la memoria de todos los nodos */
   CloseWindow();
   return 0;
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Cargar_ejemplos
 * Propósito:    Insertar tres personas de prueba en la lista.
 * Args ent/sal: cabeza_p: dirección del puntero cabeza de la lista
 */
void Cargar_ejemplos(Nodo **cabeza_p) {
   Persona p;

   Crear_persona(&p, "Ana Torres", 19, "987654321", "Av. Universitaria 1801, Lima");
   Lista_insertar_final(cabeza_p, &p);
   Crear_persona(&p, "Luis Quispe", 20, "912345678", "Jr. Amazonas 345, Cercado de Lima");
   Lista_insertar_final(cabeza_p, &p);
   Crear_persona(&p, "María Huamán", 22, "945678123", "Calle Los Pinos 120, San Miguel");
   Lista_insertar_final(cabeza_p, &p);
}  /* Cargar_ejemplos */


/*-------------------------------------------------------------------
 * Función:      Crear_persona
 * Propósito:    Llenar los campos de una persona.
 * Args entrada: nombre, edad, telefono, direccion
 * Args salida:  p: puntero a la persona que se llena
 * Notas:        snprintf copia el texto sin pasarse del tamaño del
 *               arreglo destino.
 */
void Crear_persona(Persona *p, const char *nombre, int edad,
                   const char *telefono, const char *direccion) {
   snprintf(p->nombre,    TAM_NOMBRE,    "%s", nombre);
   p->edad = edad;
   snprintf(p->telefono,  TAM_TELEFONO,  "%s", telefono);
   snprintf(p->direccion, TAM_DIRECCION, "%s", direccion);
}  /* Crear_persona */


/*-------------------------------------------------------------------
 * Función:      Dibujar_ficha
 * Propósito:    Mostrar los datos de la persona seleccionada.
 * Args entrada: p: puntero a la persona, o NULL si no hay selección
 */
void Dibujar_ficha(const Persona *p) {
   GuiPanel((Rectangle){ 340, 20, 600, 170 }, "Ficha de la persona");

   if (p == NULL) {
      GuiLabel((Rectangle){ 360, 70, 560, 24 }, "Seleccione una persona de la lista");
      return;
   }
   GuiLabel((Rectangle){ 360,  60, 560, 24 }, TextFormat("Nombre:     %s", p->nombre));
   GuiLabel((Rectangle){ 360,  90, 560, 24 }, TextFormat("Edad:       %d años", p->edad));
   GuiLabel((Rectangle){ 360, 120, 560, 24 }, TextFormat("Teléfono:   %s", p->telefono));
   GuiLabel((Rectangle){ 360, 150, 560, 24 }, TextFormat("Dirección:  %s", p->direccion));
}  /* Dibujar_ficha */


/*-------------------------------------------------------------------
 * Función:      Dibujar_formulario
 * Propósito:    Dibujar los campos de una persona y guardar en el
 *               borrador lo que el usuario escribe.
 * Args ent/sal: borrador:       puntero a la persona del formulario
 *               campo_activo_p: puntero al campo en modo edición
 */
void Dibujar_formulario(Persona *borrador, int *campo_activo_p) {
   GuiGroupBox((Rectangle){ 340, 210, 600, 215 }, "Formulario");

   GuiLabel((Rectangle){ 360, 230, 110, 32 }, "Nombre:");
   if (GuiTextBox((Rectangle){ 470, 230, 450, 32 }, borrador->nombre, TAM_NOMBRE,
                  *campo_activo_p == CAMPO_NOMBRE))
      Alternar_campo(campo_activo_p, CAMPO_NOMBRE);

   GuiLabel((Rectangle){ 360, 277, 110, 32 }, "Edad:");
   if (GuiValueBox((Rectangle){ 470, 277, 100, 32 }, NULL, &borrador->edad, 0,
                   EDAD_MAXIMA, *campo_activo_p == CAMPO_EDAD))
      Alternar_campo(campo_activo_p, CAMPO_EDAD);

   GuiLabel((Rectangle){ 360, 324, 110, 32 }, "Teléfono:");
   if (GuiTextBox((Rectangle){ 470, 324, 450, 32 }, borrador->telefono, TAM_TELEFONO,
                  *campo_activo_p == CAMPO_TELEFONO))
      Alternar_campo(campo_activo_p, CAMPO_TELEFONO);

   GuiLabel((Rectangle){ 360, 371, 110, 32 }, "Dirección:");
   if (GuiTextBox((Rectangle){ 470, 371, 450, 32 }, borrador->direccion, TAM_DIRECCION,
                  *campo_activo_p == CAMPO_DIRECCION))
      Alternar_campo(campo_activo_p, CAMPO_DIRECCION);
}  /* Dibujar_formulario */


/*-------------------------------------------------------------------
 * Función:      Alternar_campo
 * Propósito:    Activar un campo, o desactivarlo si ya estaba activo.
 * Args entrada: campo: campo sobre el que se hizo clic
 * Args ent/sal: campo_activo_p: puntero al campo activo
 */
void Alternar_campo(int *campo_activo_p, int campo) {
   if (*campo_activo_p == campo)
      *campo_activo_p = SIN_CAMPO;
   else
      *campo_activo_p = campo;
}  /* Alternar_campo */


/*-------------------------------------------------------------------
 * Función:      Poner_mensaje
 * Propósito:    Escribir el mensaje de la barra de estado.
 * Args entrada: texto:    mensaje nuevo
 *               es_error: true si el mensaje informa un error
 * Args salida:  mensaje:  arreglo de TAM_MENSAJE caracteres
 *               error_p:  puntero a la marca de error
 */
void Poner_mensaje(char mensaje[], const char *texto, bool *error_p, bool es_error) {
   snprintf(mensaje, TAM_MENSAJE, "%s", texto);
   *error_p = es_error;
}  /* Poner_mensaje */
