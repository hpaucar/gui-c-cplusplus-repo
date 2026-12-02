/* Archivo:   formulario.c
 *
 * Propósito: Formulario para capturar los datos de UNA persona
 *            (nombre, edad, teléfono y dirección) con widgets de GTK4.
 *            Al pulsar "Guardar" se validan los datos y, si son
 *            correctos, se muestran en una ficha a la derecha. Es el
 *            paso previo a la mini agenda (T05).
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -o formulario formulario.c $(pkg-config --cflags --libs gtk4)
 *            Windows (PowerShell, GTK4 instalado con MSYS2 en C:\msys64):
 *               $gtk = (pkg-config --cflags --libs gtk4) -split ' '
 *               gcc -Wall -o formulario.exe formulario.c $gtk
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./formulario
 *            Windows: .\formulario.exe
 *
 * Entrada:   Los cuatro campos del formulario.
 * Salida:    La ficha de la persona guardada o un mensaje de error.
 *
 * Notas:
 * 1.  La LÓGICA (Persona_vacia, Persona_validar, Es_telefono) es la
 *     misma que en la versión raylib: no usa GTK.
 * 2.  Todas nuestras funciones reciben valores y devuelven resultados:
 *        Persona p = Leer_formulario();
 *        resultado = Persona_validar(p);
 *        Mostrar_ficha(p);
 * 3.  GtkGrid ordena los widgets en filas y columnas:
 *        gtk_grid_attach(grid, widget, columna, fila, ancho, alto);
 * 4.  Los colores del mensaje usan las clases de estilo "success"
 *     (verde) y "error" (rojo) del tema de GTK.
 */
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <gtk/gtk.h>

#define ANCHO_VENTANA  800
#define ALTO_VENTANA   450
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

/* Resultados de la validación (posiciones del arreglo MENSAJES) */
enum { VALIDA, ERROR_NOMBRE, ERROR_EDAD, ERROR_TELEFONO, ERROR_DIRECCION };

const char MENSAJES[][TAM_MENSAJE] = {
   "Persona guardada correctamente",
   "Error: el nombre es obligatorio",
   "Error: la edad debe estar entre 1 y 120",
   "Error: el teléfono solo admite dígitos (6 a 15)",
   "Error: la dirección es obligatoria"
};

/* Tipos de mensaje */
enum { MENSAJE_NORMAL, MENSAJE_EXITO, MENSAJE_ERROR };

/* Variables globales: widgets */
GtkWidget *entrada_nombre;
GtkWidget *entrada_edad;
GtkWidget *entrada_telefono;
GtkWidget *entrada_direccion;
GtkWidget *ficha[4];            /* Una línea por campo */
GtkWidget *etiqueta_mensaje;

/* Prototipos: lógica */
Persona Persona_vacia(void);
int     Persona_validar(Persona p);
bool    Es_telefono(const char texto[]);

/* Prototipos: interfaz */
void    Al_activar(GtkApplication *app, gpointer datos);
Persona Leer_formulario(void);
void    Escribir_formulario(Persona p);
void    Mostrar_ficha(Persona p);
void    Mostrar_mensaje(const char texto[], int tipo);
void    Al_pulsar_guardar(GtkButton *boton, gpointer datos);
void    Al_pulsar_limpiar(GtkButton *boton, gpointer datos);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   GtkApplication *app;
   int resultado;

   app = gtk_application_new("pe.edu.unmsm.fisi.t04", G_APPLICATION_DEFAULT_FLAGS);
   g_signal_connect(app, "activate", G_CALLBACK(Al_activar), NULL);
   resultado = g_application_run(G_APPLICATION(app), argc, argv);
   g_object_unref(app);
   return resultado;
}  /* main */


/*===================================================================
 * LÓGICA: no usa GTK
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
 * INTERFAZ: usa GTK
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Al_activar
 * Propósito:    Crear la ventana: formulario, ficha, botones y
 *               mensaje.
 * Args entrada: app:   la aplicación (la envía GTK)
 *               datos: no se usa
 */
void Al_activar(GtkApplication *app, gpointer datos) {
   GtkWidget *ventana, *caja, *fila, *marco, *grid, *panel, *lista, *botones;
   GtkWidget *guardar, *limpiar;
   int i;

   ventana = gtk_application_window_new(app);
   gtk_window_set_title(GTK_WINDOW(ventana), "T04 - Formulario de una persona");
   gtk_window_set_default_size(GTK_WINDOW(ventana), ANCHO_VENTANA, ALTO_VENTANA);

   caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
   gtk_widget_set_margin_start(caja, 20);
   gtk_widget_set_margin_end(caja, 20);
   gtk_widget_set_margin_top(caja, 20);
   gtk_widget_set_margin_bottom(caja, 20);
   gtk_window_set_child(GTK_WINDOW(ventana), caja);

   fila = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
   gtk_widget_set_vexpand(fila, TRUE);
   gtk_box_append(GTK_BOX(caja), fila);

   /* ---- Formulario (izquierda) ---- */
   marco = gtk_frame_new("Datos de la persona");
   gtk_widget_set_hexpand(marco, TRUE);
   gtk_box_append(GTK_BOX(fila), marco);

   grid = gtk_grid_new();
   gtk_grid_set_row_spacing(GTK_GRID(grid), 12);
   gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
   gtk_widget_set_margin_start(grid, 15);
   gtk_widget_set_margin_end(grid, 15);
   gtk_widget_set_margin_top(grid, 15);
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

   /* ---- Ficha (derecha) ---- */
   panel = gtk_frame_new("Ficha guardada");
   gtk_widget_set_hexpand(panel, TRUE);
   gtk_box_append(GTK_BOX(fila), panel);

   lista = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
   gtk_widget_set_margin_start(lista, 15);
   gtk_widget_set_margin_top(lista, 15);
   gtk_frame_set_child(GTK_FRAME(panel), lista);
   for (i = 0; i < 4; i++) {
      ficha[i] = gtk_label_new("");
      gtk_label_set_xalign(GTK_LABEL(ficha[i]), 0.0f);
      gtk_box_append(GTK_BOX(lista), ficha[i]);
   }
   gtk_label_set_text(GTK_LABEL(ficha[0]), "(todavía no hay datos)");

   /* ---- Botones y mensaje ---- */
   botones = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
   guardar = gtk_button_new_with_label("Guardar");
   limpiar = gtk_button_new_with_label("Limpiar");
   gtk_widget_set_size_request(guardar, 150, 40);
   gtk_widget_set_size_request(limpiar, 150, 40);
   g_signal_connect(guardar, "clicked", G_CALLBACK(Al_pulsar_guardar), NULL);
   g_signal_connect(limpiar, "clicked", G_CALLBACK(Al_pulsar_limpiar), NULL);
   gtk_box_append(GTK_BOX(botones), guardar);
   gtk_box_append(GTK_BOX(botones), limpiar);
   gtk_box_append(GTK_BOX(caja), botones);

   etiqueta_mensaje = gtk_label_new("");
   gtk_label_set_xalign(GTK_LABEL(etiqueta_mensaje), 0.0f);
   gtk_box_append(GTK_BOX(caja), etiqueta_mensaje);
   Mostrar_mensaje("Complete los datos y pulse Guardar", MENSAJE_NORMAL);

   gtk_window_present(GTK_WINDOW(ventana));
}  /* Al_activar */


/*-------------------------------------------------------------------
 * Función:      Leer_formulario
 * Propósito:    Copiar el texto de los cuatro campos a una Persona.
 * Valor retorno: la persona leída
 */
Persona Leer_formulario(void) {
   Persona p;

   snprintf(p.nombre, TAM_NOMBRE, "%s",
            gtk_editable_get_text(GTK_EDITABLE(entrada_nombre)));
   p.edad = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(entrada_edad));
   snprintf(p.telefono, TAM_TELEFONO, "%s",
            gtk_editable_get_text(GTK_EDITABLE(entrada_telefono)));
   snprintf(p.direccion, TAM_DIRECCION, "%s",
            gtk_editable_get_text(GTK_EDITABLE(entrada_direccion)));
   return p;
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
 * Propósito:    Mostrar los datos de la persona en el panel derecho.
 * Args entrada: p: copia de la persona
 */
void Mostrar_ficha(Persona p) {
   char linea[128];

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
 * Propósito:    Escribir un mensaje bajo los botones con su color.
 * Args entrada: texto: mensaje
 *               tipo:  MENSAJE_NORMAL, MENSAJE_EXITO o MENSAJE_ERROR
 */
void Mostrar_mensaje(const char texto[], int tipo) {
   gtk_label_set_text(GTK_LABEL(etiqueta_mensaje), texto);
   gtk_widget_remove_css_class(etiqueta_mensaje, "success");
   gtk_widget_remove_css_class(etiqueta_mensaje, "error");
   if (tipo == MENSAJE_EXITO) gtk_widget_add_css_class(etiqueta_mensaje, "success");
   if (tipo == MENSAJE_ERROR) gtk_widget_add_css_class(etiqueta_mensaje, "error");
}  /* Mostrar_mensaje */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_guardar
 * Propósito:    Callback de "Guardar": valida y muestra la ficha.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_pulsar_guardar(GtkButton *boton, gpointer datos) {
   Persona p = Leer_formulario();
   int resultado = Persona_validar(p);

   if (resultado == VALIDA) {
      Mostrar_ficha(p);
      Mostrar_mensaje(MENSAJES[resultado], MENSAJE_EXITO);
   } else {
      Mostrar_mensaje(MENSAJES[resultado], MENSAJE_ERROR);
   }
}  /* Al_pulsar_guardar */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_limpiar
 * Propósito:    Callback de "Limpiar": vacía el formulario.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_pulsar_limpiar(GtkButton *boton, gpointer datos) {
   Escribir_formulario(Persona_vacia());
}  /* Al_pulsar_limpiar */
