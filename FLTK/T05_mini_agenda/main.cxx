/* Archivo:   main.cxx
 *
 * Propósito: Interfaz gráfica de la mini agenda con FLTK. Muestra la
 *            lista de contactos (Fl_Hold_Browser), la ficha de la
 *            persona seleccionada y un formulario para agregar, editar
 *            y eliminar personas. Los datos se guardan en una lista
 *            enlazada simple (ver agenda.h y agenda.cxx).
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               g++ -Wall -o mini_agenda main.cxx agenda.cxx $(fltk-config --cxxflags --ldflags)
 *            Windows (PowerShell, FLTK instalado con MSYS2 en C:\msys64):
 *               g++ -Wall -o mini_agenda.exe main.cxx agenda.cxx -mwindows -lfltk `
 *                   -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./mini_agenda
 *            Windows: .\mini_agenda.exe
 *
 * Entrada:   Nombre, edad, teléfono y dirección de cada persona;
 *            clics en la lista y en los botones.
 * Salida:    La lista de contactos y la ficha de la persona elegida.
 *
 * Notas:
 * 1.  La lista vive en la variable global "lista" (Nodo *). Al
 *     principio vale NULL: la agenda está vacía.
 * 2.  main.cxx solo se ocupa de la INTERFAZ. Toda operación sobre los
 *     datos se hace llamando a las funciones Lista_... de agenda.cxx.
 *     Esas son las ÚNICAS funciones nuestras que reciben punteros.
 * 3.  Las demás funciones reciben valores y devuelven resultados, como
 *     en T04: Persona p = Leer_formulario();
 * 4.  Fl_Hold_Browser numera sus líneas desde 1; la lista enlazada
 *     desde 0. Por eso: seleccion = navegador->value() - 1;
 */
#include <stdio.h>
#include <stdlib.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Int_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Hold_Browser.H>
#include <FL/fl_ask.H>
#include "agenda.h"

#define ANCHO_VENTANA 960
#define ALTO_VENTANA  540

/* Variables globales: datos */
Nodo *lista     = NULL;    /* Lista enlazada vacía  */
int   seleccion = -1;      /* -1: nada seleccionado */

/* Variables globales: widgets */
Fl_Box          *marco_contactos;
Fl_Input        *entrada_busqueda;
Fl_Hold_Browser *navegador;
Fl_Box          *ficha[4];
Fl_Input        *entrada_nombre;
Fl_Int_Input    *entrada_edad;
Fl_Input        *entrada_telefono;
Fl_Input        *entrada_direccion;
Fl_Box          *barra_estado;

/* Prototipos: interfaz */
void    Cargar_ejemplos(Nodo **cabeza_p);
void    Crear_panel_contactos(void);
void    Crear_ficha(void);
void    Crear_formulario(void);
void    Actualizar_lista(void);
bool    Es_posicion_valida(int posicion, int cantidad);
Persona Leer_formulario(void);
void    Escribir_formulario(Persona p);
void    Mostrar_ficha(Persona p, bool hay_seleccion);
void    Mostrar_mensaje(const char texto[], bool es_error);

/* Prototipos: callbacks */
void Al_seleccionar(Fl_Widget *w, void *datos);
void Al_buscar(Fl_Widget *w, void *datos);
void Al_editar(Fl_Widget *w, void *datos);
void Al_eliminar(Fl_Widget *w, void *datos);
void Al_agregar(Fl_Widget *w, void *datos);
void Al_guardar_cambios(Fl_Widget *w, void *datos);
void Al_limpiar(Fl_Widget *w, void *datos);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   int resultado;
   Fl_Window *ventana = new Fl_Window(ANCHO_VENTANA, ALTO_VENTANA,
                                      "T05 - Mini agenda con lista enlazada");
   Crear_panel_contactos();
   Crear_ficha();
   Crear_formulario();

   barra_estado = new Fl_Box(0, ALTO_VENTANA - 36, ANCHO_VENTANA, 36);
   barra_estado->box(FL_THIN_UP_BOX);
   barra_estado->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

   ventana->end();

   Cargar_ejemplos(&lista);
   Actualizar_lista();
   Mostrar_ficha(Persona_vacia(), false);
   Mostrar_mensaje("Bienvenido a la mini agenda", false);

   ventana->show(argc, argv);
   resultado = Fl::run();

   Lista_liberar(&lista);    /* Devolver la memoria de todos los nodos */
   return resultado;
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


/*===================================================================
 * CREACIÓN DE LA VENTANA
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Crear_panel_contactos
 * Propósito:    Crear la búsqueda, la lista y los botones Editar y
 *               Eliminar (panel izquierdo).
 */
void Crear_panel_contactos(void) {
   marco_contactos = new Fl_Box(20, 20, 300, 470);
   marco_contactos->box(FL_ENGRAVED_FRAME);
   marco_contactos->align(FL_ALIGN_TOP_LEFT | FL_ALIGN_INSIDE);

   entrada_busqueda = new Fl_Input(35, 50, 170, 32);
   Fl_Button *buscar = new Fl_Button(215, 50, 90, 32, "Buscar");
   buscar->callback(Al_buscar);

   navegador = new Fl_Hold_Browser(35, 95, 270, 330);
   navegador->format_char(0);          /* Mostrar los nombres tal cual */
   navegador->textsize(16);
   navegador->callback(Al_seleccionar);

   Fl_Button *editar = new Fl_Button(35, 440, 130, 36, "Editar");
   editar->callback(Al_editar);
   Fl_Button *eliminar = new Fl_Button(175, 440, 130, 36, "Eliminar");
   eliminar->callback(Al_eliminar);
}  /* Crear_panel_contactos */


/*-------------------------------------------------------------------
 * Función:      Crear_ficha
 * Propósito:    Crear el panel de la ficha con cuatro líneas.
 */
void Crear_ficha(void) {
   int i;
   Fl_Box *panel = new Fl_Box(340, 20, 600, 170, "Ficha de la persona");
   panel->box(FL_DOWN_BOX);
   panel->color(FL_WHITE);
   panel->align(FL_ALIGN_TOP_LEFT | FL_ALIGN_INSIDE);

   for (i = 0; i < 4; i++) {
      ficha[i] = new Fl_Box(360, 50 + 32 * i, 560, 30);
      ficha[i]->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
   }
}  /* Crear_ficha */


/*-------------------------------------------------------------------
 * Función:      Crear_formulario
 * Propósito:    Crear los campos y los botones Agregar, Guardar
 *               cambios y Limpiar.
 */
void Crear_formulario(void) {
   Fl_Box *marco = new Fl_Box(340, 210, 600, 215, "Formulario");
   marco->box(FL_ENGRAVED_FRAME);
   marco->align(FL_ALIGN_TOP_LEFT | FL_ALIGN_INSIDE);

   entrada_nombre = new Fl_Input(470, 240, 450, 32, "Nombre:");
   entrada_nombre->maximum_size(TAM_NOMBRE - 1);
   entrada_edad = new Fl_Int_Input(470, 284, 100, 32, "Edad:");
   entrada_edad->maximum_size(3);
   entrada_telefono = new Fl_Input(470, 328, 450, 32, "Teléfono:");
   entrada_telefono->maximum_size(TAM_TELEFONO - 1);
   entrada_direccion = new Fl_Input(470, 372, 450, 32, "Dirección:");
   entrada_direccion->maximum_size(TAM_DIRECCION - 1);

   Fl_Button *agregar = new Fl_Button(360, 440, 170, 36, "Agregar");
   agregar->callback(Al_agregar);
   Fl_Button *guardar = new Fl_Button(545, 440, 200, 36, "Guardar cambios");
   guardar->callback(Al_guardar_cambios);
   Fl_Button *limpiar = new Fl_Button(760, 440, 170, 36, "Limpiar");
   limpiar->callback(Al_limpiar);
}  /* Crear_formulario */


/*===================================================================
 * FUNCIONES DE LA INTERFAZ: reciben valores
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Actualizar_lista
 * Propósito:    Volver a llenar el Fl_Hold_Browser con los nombres de
 *               la lista enlazada y marcar la selección.
 */
void Actualizar_lista(void) {
   char titulo[32];
   int  cantidad = Lista_contar(lista);
   int  i;

   navegador->clear();
   for (i = 0; i < cantidad; i++)
      navegador->add(Lista_obtener(lista, i).nombre);
   if (Es_posicion_valida(seleccion, cantidad))
      navegador->value(seleccion + 1);

   snprintf(titulo, sizeof(titulo), "Contactos (%d)", cantidad);
   marco_contactos->copy_label(titulo);
   marco_contactos->window()->redraw();
}  /* Actualizar_lista */


/*-------------------------------------------------------------------
 * Función:      Es_posicion_valida
 * Propósito:    Indicar si una posición existe en la lista.
 * Args entrada: posicion: posición que se revisa
 *               cantidad: número de elementos de la lista
 * Valor retorno: true si 0 <= posicion < cantidad
 */
bool Es_posicion_valida(int posicion, int cantidad) {
   return posicion >= 0 && posicion < cantidad;
}  /* Es_posicion_valida */


/*-------------------------------------------------------------------
 * Función:      Leer_formulario
 * Propósito:    Copiar el texto de los cuatro campos a una Persona.
 * Valor retorno: la persona leída
 */
Persona Leer_formulario(void) {
   return Persona_crear(entrada_nombre->value(), atoi(entrada_edad->value()),
                        entrada_telefono->value(), entrada_direccion->value());
}  /* Leer_formulario */


/*-------------------------------------------------------------------
 * Función:      Escribir_formulario
 * Propósito:    Poner los datos de una persona en los cuatro campos.
 * Args entrada: p: copia de la persona
 */
void Escribir_formulario(Persona p) {
   char edad[8] = "";

   if (p.edad > 0) snprintf(edad, sizeof(edad), "%d", p.edad);
   entrada_nombre->value(p.nombre);
   entrada_edad->value(edad);
   entrada_telefono->value(p.telefono);
   entrada_direccion->value(p.direccion);
}  /* Escribir_formulario */


/*-------------------------------------------------------------------
 * Función:      Mostrar_ficha
 * Propósito:    Mostrar los datos de la persona seleccionada.
 * Args entrada: p:             copia de la persona
 *               hay_seleccion: false si no hay nadie seleccionado
 */
void Mostrar_ficha(Persona p, bool hay_seleccion) {
   char linea[128];

   if (!hay_seleccion) {
      ficha[0]->label("Seleccione una persona de la lista");
      ficha[1]->label("");
      ficha[2]->label("");
      ficha[3]->label("");
   } else {
      snprintf(linea, sizeof(linea), "Nombre:     %s", p.nombre);
      ficha[0]->copy_label(linea);
      snprintf(linea, sizeof(linea), "Edad:       %d años", p.edad);
      ficha[1]->copy_label(linea);
      snprintf(linea, sizeof(linea), "Teléfono:   %s", p.telefono);
      ficha[2]->copy_label(linea);
      snprintf(linea, sizeof(linea), "Dirección:  %s", p.direccion);
      ficha[3]->copy_label(linea);
   }
   ficha[0]->window()->redraw();
}  /* Mostrar_ficha */


/*-------------------------------------------------------------------
 * Función:      Mostrar_mensaje
 * Propósito:    Escribir un mensaje en la barra de estado.
 * Args entrada: texto:    mensaje
 *               es_error: true para mostrarlo en rojo
 */
void Mostrar_mensaje(const char texto[], bool es_error) {
   barra_estado->copy_label(texto);
   barra_estado->labelcolor(es_error ? FL_RED : FL_BLACK);
   barra_estado->redraw();
}  /* Mostrar_mensaje */


/*===================================================================
 * CALLBACKS: FLTK los llama cuando ocurre un evento
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Al_seleccionar
 * Propósito:    Clic en la lista: mostrar la ficha de esa persona.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_seleccionar(Fl_Widget *w, void *datos) {
   seleccion = navegador->value() - 1;      /* 0 si no hay selección -> -1 */
   Mostrar_ficha(Lista_obtener(lista, seleccion),
                 Es_posicion_valida(seleccion, Lista_contar(lista)));
}  /* Al_seleccionar */


/*-------------------------------------------------------------------
 * Función:      Al_buscar
 * Propósito:    Seleccionar la primera persona cuyo nombre contiene
 *               el texto de búsqueda.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_buscar(Fl_Widget *w, void *datos) {
   int posicion = Lista_buscar(lista, entrada_busqueda->value());

   if (posicion < 0) {
      Mostrar_mensaje("No se encontró ese nombre", true);
      return;
   }
   seleccion = posicion;
   Actualizar_lista();
   Mostrar_ficha(Lista_obtener(lista, seleccion), true);
   Mostrar_mensaje("Persona encontrada", false);
}  /* Al_buscar */


/*-------------------------------------------------------------------
 * Función:      Al_editar
 * Propósito:    Copiar la persona seleccionada al formulario.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_editar(Fl_Widget *w, void *datos) {
   if (!Es_posicion_valida(seleccion, Lista_contar(lista))) {
      Mostrar_mensaje("Seleccione una persona de la lista", true);
      return;
   }
   Escribir_formulario(Lista_obtener(lista, seleccion));
   Mostrar_mensaje("Modifique los datos y pulse Guardar cambios", false);
}  /* Al_editar */


/*-------------------------------------------------------------------
 * Función:      Al_eliminar
 * Propósito:    Eliminar la persona seleccionada, previa confirmación.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_eliminar(Fl_Widget *w, void *datos) {
   if (!Es_posicion_valida(seleccion, Lista_contar(lista))) {
      Mostrar_mensaje("Seleccione una persona de la lista", true);
      return;
   }
   if (fl_choice("¿Eliminar la persona seleccionada?", "No", "Sí", NULL) != 1)
      return;

   Lista_eliminar(&lista, seleccion);
   seleccion = -1;
   Actualizar_lista();
   Mostrar_ficha(Persona_vacia(), false);
   Mostrar_mensaje("Persona eliminada", false);
}  /* Al_eliminar */


/*-------------------------------------------------------------------
 * Función:      Al_agregar
 * Propósito:    Validar el formulario y agregar la persona al final.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_agregar(Fl_Widget *w, void *datos) {
   Persona p = Leer_formulario();
   int resultado = Persona_validar(p);

   if (resultado != VALIDA) {
      Mostrar_mensaje(MENSAJES_VALIDACION[resultado], true);
      return;
   }
   if (!Lista_insertar_final(&lista, p)) {
      Mostrar_mensaje("Error: no hay memoria", true);
      return;
   }
   seleccion = Lista_contar(lista) - 1;      /* El nuevo es el último */
   Actualizar_lista();
   Mostrar_ficha(p, true);
   Escribir_formulario(Persona_vacia());
   Mostrar_mensaje("Persona agregada", false);
}  /* Al_agregar */


/*-------------------------------------------------------------------
 * Función:      Al_guardar_cambios
 * Propósito:    Escribir el formulario sobre la persona seleccionada.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_guardar_cambios(Fl_Widget *w, void *datos) {
   Persona p = Leer_formulario();
   int resultado = Persona_validar(p);

   if (!Es_posicion_valida(seleccion, Lista_contar(lista))) {
      Mostrar_mensaje("Seleccione una persona de la lista", true);
      return;
   }
   if (resultado != VALIDA) {
      Mostrar_mensaje(MENSAJES_VALIDACION[resultado], true);
      return;
   }
   Lista_actualizar(lista, seleccion, p);
   Actualizar_lista();
   Mostrar_ficha(p, true);
   Mostrar_mensaje("Cambios guardados", false);
}  /* Al_guardar_cambios */


/*-------------------------------------------------------------------
 * Función:      Al_limpiar
 * Propósito:    Vaciar el formulario.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_limpiar(Fl_Widget *w, void *datos) {
   Escribir_formulario(Persona_vacia());
}  /* Al_limpiar */
