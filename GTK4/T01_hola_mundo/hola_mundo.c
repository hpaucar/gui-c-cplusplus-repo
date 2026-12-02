/* Archivo:   hola_mundo.c
 *
 * Propósito: Primer programa con GTK4. Abre una ventana con el texto
 *            "¡Hola Mundo!", una etiqueta (GtkLabel) y un botón
 *            (GtkButton) que muestra u oculta un saludo.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -o hola_mundo hola_mundo.c $(pkg-config --cflags --libs gtk4)
 *            Windows (PowerShell, GTK4 instalado con MSYS2 en C:\msys64):
 *               $gtk = (pkg-config --cflags --libs gtk4) -split ' '
 *               gcc -Wall -o hola_mundo.exe hola_mundo.c $gtk
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./hola_mundo
 *            Windows: .\hola_mundo.exe
 *
 * Entrada:   Clic del ratón sobre el botón "Saludar".
 * Salida:    Una ventana de 800x450 con texto y un botón.
 *
 * Notas:
 * 1.  Todo programa GTK4 sigue el mismo esquema:
 *        main crea una GtkApplication y llama a g_application_run.
 *        GTK llama a Al_activar: ahí se crean la ventana y los widgets.
 * 2.  Los widgets se ordenan dentro de "cajas" (GtkBox): una caja
 *     vertical pone sus hijos uno debajo del otro.
 * 3.  "GtkWidget *boton" es el manejador del widget que crea GTK. Con
 *     él se le dan órdenes: gtk_widget_set_visible(boton, true).
 *     Es la forma de trabajar de GTK; nuestras funciones no usan punteros.
 * 4.  Un "callback" es una función nuestra que GTK llama cuando ocurre
 *     un evento. Se conecta con g_signal_connect:
 *        g_signal_connect(boton, "clicked", G_CALLBACK(Al_pulsar_saludar), NULL);
 * 5.  Como GTK llama a los callbacks, el estado del programa se guarda
 *     en variables globales.
 */
#include <stdbool.h>
#include <gtk/gtk.h>

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450

/* Variables globales: estado del programa y widgets que cambian */
bool       mostrar_saludo = false;
GtkWidget *etiqueta_saludo;

/* Prototipos */
void Al_activar(GtkApplication *app, gpointer datos);
void Al_pulsar_saludar(GtkButton *boton, gpointer datos);
void Mostrar_saludo(bool visible);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   GtkApplication *app;
   int estado;

   app = gtk_application_new("pe.edu.unmsm.fisi.t01", G_APPLICATION_DEFAULT_FLAGS);
   g_signal_connect(app, "activate", G_CALLBACK(Al_activar), NULL);
   estado = g_application_run(G_APPLICATION(app), argc, argv);
   g_object_unref(app);
   return estado;
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Al_activar
 * Propósito:    Crear la ventana y sus widgets cuando arranca la
 *               aplicación.
 * Args entrada: app:   la aplicación (la envía GTK)
 *               datos: no se usa
 */
void Al_activar(GtkApplication *app, gpointer datos) {
   GtkWidget *ventana, *caja, *titulo, *etiqueta, *boton;

   ventana = gtk_application_window_new(app);
   gtk_window_set_title(GTK_WINDOW(ventana), "T01 - Hola Mundo con GTK4");
   gtk_window_set_default_size(GTK_WINDOW(ventana), ANCHO_VENTANA, ALTO_VENTANA);

   caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);   /* 20 px entre hijos */
   gtk_widget_set_valign(caja, GTK_ALIGN_CENTER);
   gtk_window_set_child(GTK_WINDOW(ventana), caja);

   titulo = gtk_label_new(NULL);
   gtk_label_set_markup(GTK_LABEL(titulo),
      "<span size='40pt' weight='bold' foreground='#1e50a0'>¡Hola Mundo!</span>");
   gtk_box_append(GTK_BOX(caja), titulo);

   etiqueta = gtk_label_new("Esta etiqueta es un GtkLabel de GTK4");
   gtk_box_append(GTK_BOX(caja), etiqueta);

   boton = gtk_button_new_with_label("Saludar");
   gtk_widget_set_halign(boton, GTK_ALIGN_CENTER);
   gtk_widget_set_size_request(boton, 150, 40);
   g_signal_connect(boton, "clicked", G_CALLBACK(Al_pulsar_saludar), NULL);
   gtk_box_append(GTK_BOX(caja), boton);

   etiqueta_saludo = gtk_label_new(NULL);
   gtk_label_set_markup(GTK_LABEL(etiqueta_saludo),
      "<span size='18pt' background='#66bfff'>  Bienvenido a San Marcos - FISI  </span>");
   gtk_box_append(GTK_BOX(caja), etiqueta_saludo);
   Mostrar_saludo(mostrar_saludo);

   gtk_window_present(GTK_WINDOW(ventana));
}  /* Al_activar */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_saludar
 * Propósito:    Callback del botón "Saludar": alterna el saludo.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_pulsar_saludar(GtkButton *boton, gpointer datos) {
   mostrar_saludo = !mostrar_saludo;      /* Alterna true/false */
   Mostrar_saludo(mostrar_saludo);
}  /* Al_pulsar_saludar */


/*-------------------------------------------------------------------
 * Función:      Mostrar_saludo
 * Propósito:    Mostrar u ocultar la etiqueta del saludo.
 * Args entrada: visible: true para mostrar, false para ocultar
 */
void Mostrar_saludo(bool visible) {
   gtk_widget_set_visible(etiqueta_saludo, visible);
}  /* Mostrar_saludo */
