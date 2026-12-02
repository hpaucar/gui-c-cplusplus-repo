/* Archivo:   main.c
 *
 * Propósito: Interfaz gráfica de la mini agenda con GTK4. Muestra la
 *            lista de contactos (GtkListBox), la ficha de la persona
 *            seleccionada y un formulario para agregar, editar y
 *            eliminar personas. Los datos se guardan en una lista
 *            enlazada simple (ver agenda.h y agenda.c).
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -o mini_agenda main.c agenda.c $(pkg-config --cflags --libs gtk4)
 *            Windows (PowerShell, GTK4 instalado con MSYS2 en C:\msys64):
 *               $gtk = (pkg-config --cflags --libs gtk4) -split ' '
 *               gcc -Wall -o mini_agenda.exe main.c agenda.c $gtk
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
 * 2.  main.c solo se ocupa de la INTERFAZ. Toda operación sobre los
 *     datos se hace llamando a las funciones Lista_... de agenda.c.
 *     Esas son las ÚNICAS funciones nuestras que reciben punteros.
 * 3.  Las demás funciones reciben valores y devuelven resultados, como
 *     en T04: Persona p = Leer_formulario();
 * 4.  Al vaciar y volver a llenar el GtkListBox, GTK avisa que cambió
 *     la selección. La variable "actualizando" sirve para ignorar esos
 *     avisos mientras se rellena la lista.
 */
#include <stdbool.h>
#include <stdio.h>
#include <gtk/gtk.h>
#include "agenda.h"

#define ANCHO_VENTANA 960
#define ALTO_VENTANA  540

/* Tipos de mensaje */
enum { MENSAJE_NORMAL, MENSAJE_EXITO, MENSAJE_ERROR };

/* Variables globales: datos */
Nodo *lista        = NULL;    /* Lista enlazada vacía  */
int   seleccion    = -1;      /* -1: nada seleccionado */
bool  actualizando = false;   /* ¿Se está rellenando el GtkListBox? */

/* Variables globales: widgets */
GtkWidget *ventana;
GtkWidget *marco_contactos;
GtkWidget *entrada_busqueda;
GtkWidget *caja_lista;
GtkWidget *ficha[4];
GtkWidget *entrada_nombre;
GtkWidget *entrada_edad;
GtkWidget *entrada_telefono;
GtkWidget *entrada_direccion;
GtkWidget *barra_estado;

/* Prototipos: interfaz */
void    Cargar_ejemplos(Nodo **cabeza_p);
void    Al_activar(GtkApplication *app, gpointer datos);
void    Crear_panel_contactos(GtkWidget *fila);
void    Crear_panel_derecho(GtkWidget *fila);
void    Actualizar_lista(void);
bool    Es_posicion_valida(int posicion, int cantidad);
Persona Leer_formulario(void);
void    Escribir_formulario(Persona p);
void    Mostrar_ficha(Persona p, bool hay_seleccion);
void    Mostrar_mensaje(const char texto[], int tipo);

/* Prototipos: callbacks */
void Al_seleccionar(GtkListBox *caja, GtkListBoxRow *fila, gpointer datos);
void Al_buscar(GtkButton *boton, gpointer datos);
void Al_editar(GtkButton *boton, gpointer datos);
void Al_eliminar(GtkButton *boton, gpointer datos);
void Al_responder_eliminar(GObject *origen, GAsyncResult *resultado, gpointer datos);
void Al_agregar(GtkButton *boton, gpointer datos);
void Al_guardar_cambios(GtkButton *boton, gpointer datos);
void Al_limpiar(GtkButton *boton, gpointer datos);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   GtkApplication *app;
   int resultado;

   Cargar_ejemplos(&lista);

   app = gtk_application_new("pe.edu.unmsm.fisi.t05", G_APPLICATION_DEFAULT_FLAGS);
   g_signal_connect(app, "activate", G_CALLBACK(Al_activar), NULL);
   resultado = g_application_run(G_APPLICATION(app), argc, argv);
   g_object_unref(app);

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
 * Función:      Al_activar
 * Propósito:    Crear la ventana con sus dos paneles y la barra de
 *               estado.
 * Args entrada: app:   la aplicación (la envía GTK)
 *               datos: no se usa
 */
void Al_activar(GtkApplication *app, gpointer datos) {
   GtkWidget *caja, *fila;

   ventana = gtk_application_window_new(app);
   gtk_window_set_title(GTK_WINDOW(ventana), "T05 - Mini agenda con lista enlazada");
   gtk_window_set_default_size(GTK_WINDOW(ventana), ANCHO_VENTANA, ALTO_VENTANA);

   caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
   gtk_window_set_child(GTK_WINDOW(ventana), caja);

   fila = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
   gtk_widget_set_vexpand(fila, TRUE);
   gtk_widget_set_margin_start(fila, 20);
   gtk_widget_set_margin_end(fila, 20);
   gtk_widget_set_margin_top(fila, 20);
   gtk_box_append(GTK_BOX(caja), fila);

   Crear_panel_contactos(fila);
   Crear_panel_derecho(fila);

   barra_estado = gtk_label_new("");
   gtk_label_set_xalign(GTK_LABEL(barra_estado), 0.0f);
   gtk_widget_set_margin_start(barra_estado, 10);
   gtk_widget_set_margin_bottom(barra_estado, 8);
   gtk_box_append(GTK_BOX(caja), barra_estado);

   Actualizar_lista();
   Mostrar_ficha(Persona_vacia(), false);
   Mostrar_mensaje("Bienvenido a la mini agenda", MENSAJE_NORMAL);
   gtk_window_present(GTK_WINDOW(ventana));
}  /* Al_activar */


/*-------------------------------------------------------------------
 * Función:      Crear_panel_contactos
 * Propósito:    Crear la búsqueda, la lista y los botones Editar y
 *               Eliminar.
 * Args entrada: fila: caja horizontal donde se agrega el panel
 *                     (manejador GTK)
 */
void Crear_panel_contactos(GtkWidget *fila) {
   GtkWidget *caja, *busqueda, *buscar, *desplazable, *botones, *editar, *eliminar;

   marco_contactos = gtk_frame_new("Contactos");
   gtk_widget_set_size_request(marco_contactos, 300, -1);
   gtk_box_append(GTK_BOX(fila), marco_contactos);

   caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
   gtk_widget_set_margin_start(caja, 10);
   gtk_widget_set_margin_end(caja, 10);
   gtk_widget_set_margin_top(caja, 10);
   gtk_widget_set_margin_bottom(caja, 10);
   gtk_frame_set_child(GTK_FRAME(marco_contactos), caja);

   busqueda = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
   entrada_busqueda = gtk_entry_new();
   gtk_widget_set_hexpand(entrada_busqueda, TRUE);
   buscar = gtk_button_new_with_label("Buscar");
   g_signal_connect(buscar, "clicked", G_CALLBACK(Al_buscar), NULL);
   gtk_box_append(GTK_BOX(busqueda), entrada_busqueda);
   gtk_box_append(GTK_BOX(busqueda), buscar);
   gtk_box_append(GTK_BOX(caja), busqueda);

   caja_lista = gtk_list_box_new();
   gtk_list_box_set_selection_mode(GTK_LIST_BOX(caja_lista), GTK_SELECTION_SINGLE);
   g_signal_connect(caja_lista, "row-selected", G_CALLBACK(Al_seleccionar), NULL);
   desplazable = gtk_scrolled_window_new();          /* Barra de desplazamiento */
   gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(desplazable), caja_lista);
   gtk_widget_set_vexpand(desplazable, TRUE);
   gtk_box_append(GTK_BOX(caja), desplazable);

   botones = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
   gtk_box_set_homogeneous(GTK_BOX(botones), TRUE);
   editar   = gtk_button_new_with_label("Editar");
   eliminar = gtk_button_new_with_label("Eliminar");
   g_signal_connect(editar,   "clicked", G_CALLBACK(Al_editar),   NULL);
   g_signal_connect(eliminar, "clicked", G_CALLBACK(Al_eliminar), NULL);
   gtk_box_append(GTK_BOX(botones), editar);
   gtk_box_append(GTK_BOX(botones), eliminar);
   gtk_box_append(GTK_BOX(caja), botones);
}  /* Crear_panel_contactos */


/*-------------------------------------------------------------------
 * Función:      Crear_panel_derecho
 * Propósito:    Crear la ficha, el formulario y los botones Agregar,
 *               Guardar cambios y Limpiar.
 * Args entrada: fila: caja horizontal donde se agrega el panel
 *                     (manejador GTK)
 */
void Crear_panel_derecho(GtkWidget *fila) {
   GtkWidget *caja, *panel, *lineas, *marco, *grid, *botones;
   GtkWidget *agregar, *guardar, *limpiar;
   int i;

   caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
   gtk_widget_set_hexpand(caja, TRUE);
   gtk_box_append(GTK_BOX(fila), caja);

   /* Ficha */
   panel = gtk_frame_new("Ficha de la persona");
   gtk_box_append(GTK_BOX(caja), panel);
   lineas = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
   gtk_widget_set_margin_start(lineas, 15);
   gtk_widget_set_margin_top(lineas, 10);
   gtk_widget_set_margin_bottom(lineas, 10);
   gtk_frame_set_child(GTK_FRAME(panel), lineas);
   for (i = 0; i < 4; i++) {
      ficha[i] = gtk_label_new("");
      gtk_label_set_xalign(GTK_LABEL(ficha[i]), 0.0f);
      gtk_box_append(GTK_BOX(lineas), ficha[i]);
   }

   /* Formulario */
   marco = gtk_frame_new("Formulario");
   gtk_widget_set_vexpand(marco, TRUE);
   gtk_box_append(GTK_BOX(caja), marco);
   grid = gtk_grid_new();
   gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
   gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
   gtk_widget_set_margin_start(grid, 15);
   gtk_widget_set_margin_end(grid, 15);
   gtk_widget_set_margin_top(grid, 10);
   gtk_frame_set_child(GTK_FRAME(marco), grid);

   entrada_nombre    = gtk_entry_new();
   entrada_edad      = gtk_spin_button_new_with_range(0, EDAD_MAXIMA, 1);
   entrada_telefono  = gtk_entry_new();
   entrada_direccion = gtk_entry_new();
   gtk_entry_set_max_length(GTK_ENTRY(entrada_nombre),    TAM_NOMBRE - 1);
   gtk_entry_set_max_length(GTK_ENTRY(entrada_telefono),  TAM_TELEFONO - 1);
   gtk_entry_set_max_length(GTK_ENTRY(entrada_direccion), TAM_DIRECCION - 1);
   gtk_widget_set_hexpand(entrada_nombre, TRUE);
   gtk_widget_set_halign(entrada_edad, GTK_ALIGN_START);

   gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Nombre:"),    0, 0, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), entrada_nombre,              1, 0, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Edad:"),      0, 1, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), entrada_edad,                1, 1, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Teléfono:"),  0, 2, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), entrada_telefono,            1, 2, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Dirección:"), 0, 3, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), entrada_direccion,           1, 3, 1, 1);

   /* Botones */
   botones = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 15);
   gtk_box_set_homogeneous(GTK_BOX(botones), TRUE);
   agregar = gtk_button_new_with_label("Agregar");
   guardar = gtk_button_new_with_label("Guardar cambios");
   limpiar = gtk_button_new_with_label("Limpiar");
   g_signal_connect(agregar, "clicked", G_CALLBACK(Al_agregar),         NULL);
   g_signal_connect(guardar, "clicked", G_CALLBACK(Al_guardar_cambios), NULL);
   g_signal_connect(limpiar, "clicked", G_CALLBACK(Al_limpiar),         NULL);
   gtk_box_append(GTK_BOX(botones), agregar);
   gtk_box_append(GTK_BOX(botones), guardar);
   gtk_box_append(GTK_BOX(botones), limpiar);
   gtk_box_append(GTK_BOX(caja), botones);
}  /* Crear_panel_derecho */


/*===================================================================
 * FUNCIONES DE LA INTERFAZ: reciben valores
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Actualizar_lista
 * Propósito:    Volver a llenar el GtkListBox con los nombres de la
 *               lista enlazada y marcar la selección.
 */
void Actualizar_lista(void) {
   char titulo[32];
   int  cantidad = Lista_contar(lista);
   int  i;
   GtkWidget *etiqueta;

   actualizando = true;
   gtk_list_box_remove_all(GTK_LIST_BOX(caja_lista));
   for (i = 0; i < cantidad; i++) {
      etiqueta = gtk_label_new(Lista_obtener(lista, i).nombre);
      gtk_label_set_xalign(GTK_LABEL(etiqueta), 0.0f);
      gtk_widget_set_margin_start(etiqueta, 6);
      gtk_widget_set_margin_top(etiqueta, 4);
      gtk_widget_set_margin_bottom(etiqueta, 4);
      gtk_list_box_append(GTK_LIST_BOX(caja_lista), etiqueta);
   }
   if (Es_posicion_valida(seleccion, cantidad))
      gtk_list_box_select_row(GTK_LIST_BOX(caja_lista),
                              gtk_list_box_get_row_at_index(GTK_LIST_BOX(caja_lista),
                                                            seleccion));
   actualizando = false;

   snprintf(titulo, sizeof(titulo), "Contactos (%d)", cantidad);
   gtk_frame_set_label(GTK_FRAME(marco_contactos), titulo);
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
   return Persona_crear(gtk_editable_get_text(GTK_EDITABLE(entrada_nombre)),
                        gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(entrada_edad)),
                        gtk_editable_get_text(GTK_EDITABLE(entrada_telefono)),
                        gtk_editable_get_text(GTK_EDITABLE(entrada_direccion)));
}  /* Leer_formulario */


/*-------------------------------------------------------------------
 * Función:      Escribir_formulario
 * Propósito:    Poner los datos de una persona en los cuatro campos.
 * Args entrada: p: copia de la persona
 */
void Escribir_formulario(Persona p) {
   gtk_editable_set_text(GTK_EDITABLE(entrada_nombre), p.nombre);
   gtk_spin_button_set_value(GTK_SPIN_BUTTON(entrada_edad), p.edad);
   gtk_editable_set_text(GTK_EDITABLE(entrada_telefono), p.telefono);
   gtk_editable_set_text(GTK_EDITABLE(entrada_direccion), p.direccion);
}  /* Escribir_formulario */


/*-------------------------------------------------------------------
 * Función:      Mostrar_ficha
 * Propósito:    Mostrar los datos de la persona seleccionada.
 * Args entrada: p:             copia de la persona
 *               hay_seleccion: false si no hay nadie seleccionado
 */
void Mostrar_ficha(Persona p, bool hay_seleccion) {
   char linea[128];
   int  i;

   if (!hay_seleccion) {
      gtk_label_set_text(GTK_LABEL(ficha[0]), "Seleccione una persona de la lista");
      for (i = 1; i < 4; i++)
         gtk_label_set_text(GTK_LABEL(ficha[i]), "");
      return;
   }
   snprintf(linea, sizeof(linea), "Nombre:     %s", p.nombre);
   gtk_label_set_text(GTK_LABEL(ficha[0]), linea);
   snprintf(linea, sizeof(linea), "Edad:       %d años", p.edad);
   gtk_label_set_text(GTK_LABEL(ficha[1]), linea);
   snprintf(linea, sizeof(linea), "Teléfono:   %s", p.telefono);
   gtk_label_set_text(GTK_LABEL(ficha[2]), linea);
   snprintf(linea, sizeof(linea), "Dirección:  %s", p.direccion);
   gtk_label_set_text(GTK_LABEL(ficha[3]), linea);
}  /* Mostrar_ficha */


/*-------------------------------------------------------------------
 * Función:      Mostrar_mensaje
 * Propósito:    Escribir un mensaje en la barra de estado.
 * Args entrada: texto: mensaje
 *               tipo:  MENSAJE_NORMAL, MENSAJE_EXITO o MENSAJE_ERROR
 */
void Mostrar_mensaje(const char texto[], int tipo) {
   gtk_label_set_text(GTK_LABEL(barra_estado), texto);
   gtk_widget_remove_css_class(barra_estado, "success");
   gtk_widget_remove_css_class(barra_estado, "error");
   if (tipo == MENSAJE_EXITO) gtk_widget_add_css_class(barra_estado, "success");
   if (tipo == MENSAJE_ERROR) gtk_widget_add_css_class(barra_estado, "error");
}  /* Mostrar_mensaje */


/*===================================================================
 * CALLBACKS: GTK los llama cuando ocurre un evento
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Al_seleccionar
 * Propósito:    Clic en la lista: mostrar la ficha de esa persona.
 * Args entrada: fila: fila elegida, o NULL si no hay; el resto no se usa
 */
void Al_seleccionar(GtkListBox *caja, GtkListBoxRow *fila, gpointer datos) {
   if (actualizando) return;            /* Aviso producido al rellenar */

   seleccion = (fila == NULL) ? -1 : gtk_list_box_row_get_index(fila);
   Mostrar_ficha(Lista_obtener(lista, seleccion),
                 Es_posicion_valida(seleccion, Lista_contar(lista)));
}  /* Al_seleccionar */


/*-------------------------------------------------------------------
 * Función:      Al_buscar
 * Propósito:    Seleccionar la primera persona cuyo nombre contiene
 *               el texto de búsqueda.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_buscar(GtkButton *boton, gpointer datos) {
   int posicion = Lista_buscar(lista, gtk_editable_get_text(GTK_EDITABLE(entrada_busqueda)));

   if (posicion < 0) {
      Mostrar_mensaje("No se encontró ese nombre", MENSAJE_ERROR);
      return;
   }
   seleccion = posicion;
   Actualizar_lista();
   Mostrar_ficha(Lista_obtener(lista, seleccion), true);
   Mostrar_mensaje("Persona encontrada", MENSAJE_EXITO);
}  /* Al_buscar */


/*-------------------------------------------------------------------
 * Función:      Al_editar
 * Propósito:    Copiar la persona seleccionada al formulario.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_editar(GtkButton *boton, gpointer datos) {
   if (!Es_posicion_valida(seleccion, Lista_contar(lista))) {
      Mostrar_mensaje("Seleccione una persona de la lista", MENSAJE_ERROR);
      return;
   }
   Escribir_formulario(Lista_obtener(lista, seleccion));
   Mostrar_mensaje("Modifique los datos y pulse Guardar cambios", MENSAJE_NORMAL);
}  /* Al_editar */


/*-------------------------------------------------------------------
 * Función:      Al_eliminar
 * Propósito:    Preguntar si se elimina la persona seleccionada.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 * Notas:        La respuesta llega después, en Al_responder_eliminar.
 */
void Al_eliminar(GtkButton *boton, gpointer datos) {
   const char *botones[] = { "No", "Sí", NULL };
   GtkAlertDialog *dialogo;

   if (!Es_posicion_valida(seleccion, Lista_contar(lista))) {
      Mostrar_mensaje("Seleccione una persona de la lista", MENSAJE_ERROR);
      return;
   }
   dialogo = gtk_alert_dialog_new("¿Eliminar la persona seleccionada?");
   gtk_alert_dialog_set_buttons(dialogo, botones);
   gtk_alert_dialog_set_cancel_button(dialogo, 0);
   gtk_alert_dialog_choose(dialogo, GTK_WINDOW(ventana), NULL,
                           Al_responder_eliminar, NULL);
   g_object_unref(dialogo);
}  /* Al_eliminar */


/*-------------------------------------------------------------------
 * Función:      Al_responder_eliminar
 * Propósito:    Eliminar la persona si la respuesta fue "Sí".
 * Args entrada: origen, resultado, datos: los envía GTK
 */
void Al_responder_eliminar(GObject *origen, GAsyncResult *resultado, gpointer datos) {
   int respuesta = gtk_alert_dialog_choose_finish(GTK_ALERT_DIALOG(origen),
                                                  resultado, NULL);
   if (respuesta != 1) return;

   Lista_eliminar(&lista, seleccion);
   seleccion = -1;
   Actualizar_lista();
   Mostrar_ficha(Persona_vacia(), false);
   Mostrar_mensaje("Persona eliminada", MENSAJE_EXITO);
}  /* Al_responder_eliminar */


/*-------------------------------------------------------------------
 * Función:      Al_agregar
 * Propósito:    Validar el formulario y agregar la persona al final.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_agregar(GtkButton *boton, gpointer datos) {
   Persona p = Leer_formulario();
   int resultado = Persona_validar(p);

   if (resultado != VALIDA) {
      Mostrar_mensaje(MENSAJES_VALIDACION[resultado], MENSAJE_ERROR);
      return;
   }
   if (!Lista_insertar_final(&lista, p)) {
      Mostrar_mensaje("Error: no hay memoria", MENSAJE_ERROR);
      return;
   }
   seleccion = Lista_contar(lista) - 1;      /* El nuevo es el último */
   Actualizar_lista();
   Mostrar_ficha(p, true);
   Escribir_formulario(Persona_vacia());
   Mostrar_mensaje("Persona agregada", MENSAJE_EXITO);
}  /* Al_agregar */


/*-------------------------------------------------------------------
 * Función:      Al_guardar_cambios
 * Propósito:    Escribir el formulario sobre la persona seleccionada.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_guardar_cambios(GtkButton *boton, gpointer datos) {
   Persona p = Leer_formulario();
   int resultado = Persona_validar(p);

   if (!Es_posicion_valida(seleccion, Lista_contar(lista))) {
      Mostrar_mensaje("Seleccione una persona de la lista", MENSAJE_ERROR);
      return;
   }
   if (resultado != VALIDA) {
      Mostrar_mensaje(MENSAJES_VALIDACION[resultado], MENSAJE_ERROR);
      return;
   }
   Lista_actualizar(lista, seleccion, p);
   Actualizar_lista();
   Mostrar_ficha(p, true);
   Mostrar_mensaje("Cambios guardados", MENSAJE_EXITO);
}  /* Al_guardar_cambios */


/*-------------------------------------------------------------------
 * Función:      Al_limpiar
 * Propósito:    Vaciar el formulario.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_limpiar(GtkButton *boton, gpointer datos) {
   Escribir_formulario(Persona_vacia());
}  /* Al_limpiar */
