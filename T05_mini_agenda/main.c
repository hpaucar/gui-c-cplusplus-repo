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
 *     datos se hace llamando a las funciones Lista_... de agenda.c.
 *     Esas son las ÚNICAS funciones que reciben punteros.
 * 3.  Las funciones de este archivo reciben valores y devuelven el
 *     resultado, como en T04:  form = Dibujar_formulario(form);
 * 4.  "Editar" copia la persona seleccionada al formulario.
 *     "Guardar cambios" la escribe de nuevo en la lista con
 *     Lista_actualizar.
 * 5.  La vista muestra hasta MAX_VISTA nombres; la lista enlazada no
 *     tiene ese límite.
 * 6.  Algunos widgets de raygui piden direcciones (&scroll, &f.p.edad).
 *     Es una regla de la biblioteca raygui.
 */
#include <stdbool.h>
#include "raylib.h"
#include "agenda.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define ANCHO_VENTANA 960
#define ALTO_VENTANA  540
#define MAX_VISTA     200

/* Campos de texto que pueden estar en modo edición */
enum { SIN_CAMPO = -1, CAMPO_BUSQUEDA, CAMPO_NOMBRE, CAMPO_EDAD,
       CAMPO_TELEFONO, CAMPO_DIRECCION };

typedef struct {
   Persona p;                       /* Persona que se está escribiendo */
   char    busqueda[TAM_NOMBRE];    /* Texto del cuadro de búsqueda    */
   int     campo_activo;            /* Campo en modo edición           */
} Formulario;

/* Prototipos */
void       Cargar_ejemplos(Nodo **cabeza_p);
Formulario Formulario_vacio(void);
Formulario Dibujar_formulario(Formulario f);
void       Dibujar_ficha(Persona p, bool hay_seleccion);
int        Alternar_campo(int campo_activo, int campo);

/*-------------------------------------------------------------------*/
int main(void) {
   Nodo       *lista = NULL;             /* Lista enlazada vacía     */
   Formulario  form;
   const char *nombres[MAX_VISTA];       /* Nombres para la vista    */
   int         cantidad;
   int         seleccion = -1;           /* -1: nada seleccionado    */
   bool        hay_seleccion;
   int         scroll = 0, foco = -1;    /* Usados por GuiListViewEx */
   int         resultado;
   char        mensaje[TAM_MENSAJE] = "Bienvenido a la mini agenda";
   bool        error = false;
   bool        confirmar_borrado = false;
   int         respuesta;

   InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "T05 - Mini agenda con lista enlazada");
   SetTargetFPS(60);
   GuiSetStyle(DEFAULT, TEXT_SIZE, 18);
   GuiSetStyle(LISTVIEW, LIST_ITEMS_HEIGHT, 30);

   form = Formulario_vacio();
   Cargar_ejemplos(&lista);

   while (!WindowShouldClose()) {
      cantidad      = Lista_nombres(lista, nombres, MAX_VISTA);
      hay_seleccion = seleccion >= 0 && seleccion < Lista_contar(lista);

      BeginDrawing();
         ClearBackground(RAYWHITE);
         if (confirmar_borrado) GuiLock();   /* Bloquea todo menos el MessageBox */

         /* ---- Panel izquierdo: búsqueda y lista ---- */
         GuiGroupBox((Rectangle){ 20, 20, 300, 470 },
                     TextFormat("Contactos (%d)", Lista_contar(lista)));
         if (GuiButton((Rectangle){ 215, 40, 90, 32 }, "Buscar")) {
            form.campo_activo = SIN_CAMPO;
            seleccion = Lista_buscar(lista, form.busqueda);
            error = seleccion < 0;
            TextCopy(mensaje, error ? "No se encontró ese nombre" : "Persona encontrada");
         }

         GuiListViewEx((Rectangle){ 35, 85, 270, 340 }, nombres, cantidad,
                       &scroll, &seleccion, &foco);

         if (GuiButton((Rectangle){ 35, 440, 130, 36 }, "Editar")) {
            if (hay_seleccion) {
               form.p = Lista_obtener(lista, seleccion);   /* Copia al formulario */
               error  = false;
               TextCopy(mensaje, "Modifique los datos y pulse Guardar cambios");
            } else {
               error = true;
               TextCopy(mensaje, "Seleccione una persona de la lista");
            }
         }
         if (GuiButton((Rectangle){ 175, 440, 130, 36 }, "Eliminar")) {
            if (hay_seleccion) {
               confirmar_borrado = true;
            } else {
               error = true;
               TextCopy(mensaje, "Seleccione una persona de la lista");
            }
         }

         /* ---- Panel derecho: ficha y formulario ---- */
         Dibujar_ficha(Lista_obtener(lista, seleccion), hay_seleccion);
         form = Dibujar_formulario(form);

         if (GuiButton((Rectangle){ 360, 440, 170, 36 }, "Agregar")) {
            form.campo_activo = SIN_CAMPO;
            resultado = Persona_validar(form.p);
            if (resultado != VALIDA) {
               error = true;
               TextCopy(mensaje, MENSAJES_VALIDACION[resultado]);
            } else if (Lista_insertar_final(&lista, form.p)) {
               seleccion = Lista_contar(lista) - 1;   /* El nuevo es el último */
               form.p    = Persona_vacia();
               error     = false;
               TextCopy(mensaje, "Persona agregada");
            } else {
               error = true;
               TextCopy(mensaje, "Error: no hay memoria");
            }
         }
         if (GuiButton((Rectangle){ 545, 440, 200, 36 }, "Guardar cambios")) {
            form.campo_activo = SIN_CAMPO;
            resultado = Persona_validar(form.p);
            if (!hay_seleccion) {
               error = true;
               TextCopy(mensaje, "Seleccione una persona de la lista");
            } else if (resultado != VALIDA) {
               error = true;
               TextCopy(mensaje, MENSAJES_VALIDACION[resultado]);
            } else {
               Lista_actualizar(lista, seleccion, form.p);
               error = false;
               TextCopy(mensaje, "Cambios guardados");
            }
         }
         if (GuiButton((Rectangle){ 760, 440, 170, 36 }, "Limpiar")) {
            form.p            = Persona_vacia();
            form.campo_activo = SIN_CAMPO;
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
               error     = false;
               TextCopy(mensaje, "Persona eliminada");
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
 * Notas:        Recibe un puntero porque trabaja con la lista enlazada.
 */
void Cargar_ejemplos(Nodo **cabeza_p) {
   Lista_insertar_final(cabeza_p, Persona_crear("Ana Torres", 19, "987654321",
                                                "Av. Universitaria 1801, Lima"));
   Lista_insertar_final(cabeza_p, Persona_crear("Luis Quispe", 20, "912345678",
                                                "Jr. Amazonas 345, Cercado de Lima"));
   Lista_insertar_final(cabeza_p, Persona_crear("María Huamán", 22, "945678123",
                                                "Calle Los Pinos 120, San Miguel"));
}  /* Cargar_ejemplos */


/*-------------------------------------------------------------------
 * Función:      Formulario_vacio
 * Propósito:    Crear un formulario sin datos y sin campo activo.
 * Valor retorno: el formulario vacío
 */
Formulario Formulario_vacio(void) {
   Formulario f;

   f.p            = Persona_vacia();
   f.busqueda[0]  = '\0';
   f.campo_activo = SIN_CAMPO;
   return f;
}  /* Formulario_vacio */


/*-------------------------------------------------------------------
 * Función:      Dibujar_formulario
 * Propósito:    Dibujar el cuadro de búsqueda y los campos de una
 *               persona, y guardar lo que el usuario escribe.
 * Args entrada: f: copia del formulario actual
 * Valor retorno: el formulario con los cambios del usuario
 */
Formulario Dibujar_formulario(Formulario f) {
   if (GuiTextBox((Rectangle){ 35, 40, 170, 32 }, f.busqueda, TAM_NOMBRE,
                  f.campo_activo == CAMPO_BUSQUEDA))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_BUSQUEDA);

   GuiGroupBox((Rectangle){ 340, 210, 600, 215 }, "Formulario");

   GuiLabel((Rectangle){ 360, 230, 110, 32 }, "Nombre:");
   if (GuiTextBox((Rectangle){ 470, 230, 450, 32 }, f.p.nombre, TAM_NOMBRE,
                  f.campo_activo == CAMPO_NOMBRE))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_NOMBRE);

   GuiLabel((Rectangle){ 360, 277, 110, 32 }, "Edad:");
   if (GuiValueBox((Rectangle){ 470, 277, 100, 32 }, NULL, &f.p.edad, 0,
                   EDAD_MAXIMA, f.campo_activo == CAMPO_EDAD))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_EDAD);

   GuiLabel((Rectangle){ 360, 324, 110, 32 }, "Teléfono:");
   if (GuiTextBox((Rectangle){ 470, 324, 450, 32 }, f.p.telefono, TAM_TELEFONO,
                  f.campo_activo == CAMPO_TELEFONO))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_TELEFONO);

   GuiLabel((Rectangle){ 360, 371, 110, 32 }, "Dirección:");
   if (GuiTextBox((Rectangle){ 470, 371, 450, 32 }, f.p.direccion, TAM_DIRECCION,
                  f.campo_activo == CAMPO_DIRECCION))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_DIRECCION);

   return f;
}  /* Dibujar_formulario */


/*-------------------------------------------------------------------
 * Función:      Dibujar_ficha
 * Propósito:    Mostrar los datos de la persona seleccionada.
 * Args entrada: p:             copia de la persona
 *               hay_seleccion: false si no hay nadie seleccionado
 */
void Dibujar_ficha(Persona p, bool hay_seleccion) {
   GuiPanel((Rectangle){ 340, 20, 600, 170 }, "Ficha de la persona");

   if (!hay_seleccion) {
      GuiLabel((Rectangle){ 360, 70, 560, 24 }, "Seleccione una persona de la lista");
      return;
   }
   GuiLabel((Rectangle){ 360,  60, 560, 24 }, TextFormat("Nombre:     %s", p.nombre));
   GuiLabel((Rectangle){ 360,  90, 560, 24 }, TextFormat("Edad:       %d años", p.edad));
   GuiLabel((Rectangle){ 360, 120, 560, 24 }, TextFormat("Teléfono:   %s", p.telefono));
   GuiLabel((Rectangle){ 360, 150, 560, 24 }, TextFormat("Dirección:  %s", p.direccion));
}  /* Dibujar_ficha */


/*-------------------------------------------------------------------
 * Función:      Alternar_campo
 * Propósito:    Activar un campo, o desactivarlo si ya estaba activo.
 * Args entrada: campo_activo: campo activo actual
 *               campo:        campo sobre el que se hizo clic
 * Valor retorno: el nuevo campo activo
 */
int Alternar_campo(int campo_activo, int campo) {
   if (campo_activo == campo)
      return SIN_CAMPO;
   return campo;
}  /* Alternar_campo */
