/* Archivo:   contador.c
 *
 * Propósito: Manejar eventos con botones de GTK4, el teclado y el
 *            ratón. Un contador entero se modifica con los botones
 *            "+1", "-1" y "Reiniciar", o con las teclas ARRIBA, ABAJO
 *            y R. Antes de reiniciar se pide confirmación con un
 *            GtkAlertDialog.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -o contador contador.c $(pkg-config --cflags --libs gtk4)
 *            Windows (PowerShell, GTK4 instalado con MSYS2 en C:\msys64):
 *               $gtk = (pkg-config --cflags --libs gtk4) -split ' '
 *               gcc -Wall -o contador.exe contador.c $gtk
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./contador
 *            Windows: .\contador.exe
 *
 * Entrada:   Clics en los botones; teclas ARRIBA, ABAJO y R.
 * Salida:    El valor del contador, su paridad y la posición del ratón.
 *
 * Notas:
 * 1.  Las funciones de lógica reciben los argumentos POR VALOR y
 *     DEVUELVEN el resultado:
 *        contador_actual = Incrementar(contador_actual, VALOR_MAXIMO);
 * 2.  El teclado y el ratón se escuchan con "controladores de eventos"
 *     que se agregan a la ventana:
 *        GtkEventControllerKey    -> señal "key-pressed"
 *        GtkEventControllerMotion -> señal "motion"
 * 3.  GtkAlertDialog no espera la respuesta: cuando el usuario pulsa un
 *     botón, GTK llama a Al_responder_reinicio con el resultado.
 */
#include <stdbool.h>
#include <stdio.h>
#include <gtk/gtk.h>

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450
#define VALOR_MINIMO  0
#define VALOR_MAXIMO  100

/* Variables globales: estado del programa y widgets que cambian */
int        contador_actual = 0;
GtkWidget *ventana;
GtkWidget *etiqueta_valor;
GtkWidget *etiqueta_paridad;
GtkWidget *barra_estado;

/* Prototipos: lógica */
int  Incrementar(int contador, int maximo);
int  Decrementar(int contador, int minimo);
bool Es_par(int valor);

/* Prototipos: interfaz */
void     Al_activar(GtkApplication *app, gpointer datos);
void     Al_pulsar_mas(GtkButton *boton, gpointer datos);
void     Al_pulsar_menos(GtkButton *boton, gpointer datos);
void     Al_pulsar_reiniciar(GtkButton *boton, gpointer datos);
void     Al_responder_reinicio(GObject *origen, GAsyncResult *resultado, gpointer datos);
gboolean Al_pulsar_tecla(GtkEventControllerKey *control, guint tecla, guint codigo,
                         GdkModifierType modificadores, gpointer datos);
void     Al_mover_raton(GtkEventControllerMotion *control, double x, double y,
                        gpointer datos);
void     Mostrar_contador(int valor);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   GtkApplication *app;
   int estado;

   app = gtk_application_new("pe.edu.unmsm.fisi.t02", G_APPLICATION_DEFAULT_FLAGS);
   g_signal_connect(app, "activate", G_CALLBACK(Al_activar), NULL);
   estado = g_application_run(G_APPLICATION(app), argc, argv);
   g_object_unref(app);
   return estado;
}  /* main */


/*===================================================================
 * LÓGICA: no usa GTK
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Incrementar
 * Propósito:    Calcular el contador más 1, sin pasar del máximo.
 * Args entrada: contador: valor actual
 *               maximo:   valor más alto permitido
 * Valor retorno: el nuevo valor del contador
 */
int Incrementar(int contador, int maximo) {
   if (contador < maximo)
      contador++;           /* Cambia la copia local */
   return contador;         /* Quien llama recibe el nuevo valor */
}  /* Incrementar */


/*-------------------------------------------------------------------
 * Función:      Decrementar
 * Propósito:    Calcular el contador menos 1, sin bajar del mínimo.
 * Args entrada: contador: valor actual
 *               minimo:   valor más bajo permitido
 * Valor retorno: el nuevo valor del contador
 */
int Decrementar(int contador, int minimo) {
   if (contador > minimo)
      contador--;
   return contador;
}  /* Decrementar */


/*-------------------------------------------------------------------
 * Función:      Es_par
 * Propósito:    Indicar si un número es par.
 * Args entrada: valor
 * Valor retorno: true si valor es par, false si es impar
 */
bool Es_par(int valor) {
   return valor % 2 == 0;
}  /* Es_par */


/*===================================================================
 * INTERFAZ: usa GTK
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Al_activar
 * Propósito:    Crear la ventana, los widgets y los controladores de
 *               teclado y ratón.
 * Args entrada: app:   la aplicación (la envía GTK)
 *               datos: no se usa
 */
void Al_activar(GtkApplication *app, gpointer datos) {
   GtkWidget *caja, *titulo, *fila, *ayuda, *menos, *reiniciar, *mas;
   GtkEventController *teclado, *raton;

   ventana = gtk_application_window_new(app);
   gtk_window_set_title(GTK_WINDOW(ventana), "T02 - Botones y eventos");
   gtk_window_set_default_size(GTK_WINDOW(ventana), ANCHO_VENTANA, ALTO_VENTANA);

   caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
   gtk_window_set_child(GTK_WINDOW(ventana), caja);

   titulo = gtk_label_new(NULL);
   gtk_label_set_markup(GTK_LABEL(titulo),
      "<span size='28pt' foreground='#1e50a0'>Contador con eventos</span>");
   gtk_widget_set_margin_top(titulo, 20);
   gtk_box_append(GTK_BOX(caja), titulo);

   etiqueta_valor   = gtk_label_new(NULL);
   etiqueta_paridad = gtk_label_new(NULL);
   gtk_box_append(GTK_BOX(caja), etiqueta_valor);
   gtk_box_append(GTK_BOX(caja), etiqueta_paridad);

   /* Fila horizontal con los tres botones */
   fila = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 40);
   gtk_widget_set_halign(fila, GTK_ALIGN_CENTER);
   menos = gtk_button_new_with_label("-1");
   gtk_widget_set_size_request(menos, 120, 50);
   g_signal_connect(menos, "clicked", G_CALLBACK(Al_pulsar_menos), NULL);
   gtk_box_append(GTK_BOX(fila), menos);

   reiniciar = gtk_button_new_with_label("Reiniciar");
   gtk_widget_set_size_request(reiniciar, 120, 50);
   g_signal_connect(reiniciar, "clicked", G_CALLBACK(Al_pulsar_reiniciar), NULL);
   gtk_box_append(GTK_BOX(fila), reiniciar);

   mas = gtk_button_new_with_label("+1");
   gtk_widget_set_size_request(mas, 120, 50);
   g_signal_connect(mas, "clicked", G_CALLBACK(Al_pulsar_mas), NULL);
   gtk_box_append(GTK_BOX(fila), mas);
   gtk_box_append(GTK_BOX(caja), fila);

   ayuda = gtk_label_new("Teclado: ARRIBA = +1, ABAJO = -1, R = reiniciar");
   gtk_box_append(GTK_BOX(caja), ayuda);

   barra_estado = gtk_label_new("Ratón: (0, 0)");
   gtk_label_set_xalign(GTK_LABEL(barra_estado), 0.0f);
   gtk_widget_set_vexpand(barra_estado, TRUE);          /* Empuja hacia abajo */
   gtk_widget_set_valign(barra_estado, GTK_ALIGN_END);
   gtk_widget_set_margin_start(barra_estado, 10);
   gtk_widget_set_margin_bottom(barra_estado, 8);
   gtk_box_append(GTK_BOX(caja), barra_estado);

   /* Controlador de teclado: recibe las teclas antes que los botones */
   teclado = gtk_event_controller_key_new();
   gtk_event_controller_set_propagation_phase(teclado, GTK_PHASE_CAPTURE);
   g_signal_connect(teclado, "key-pressed", G_CALLBACK(Al_pulsar_tecla), NULL);
   gtk_widget_add_controller(ventana, teclado);

   /* Controlador de movimiento del ratón */
   raton = gtk_event_controller_motion_new();
   g_signal_connect(raton, "motion", G_CALLBACK(Al_mover_raton), NULL);
   gtk_widget_add_controller(ventana, raton);

   Mostrar_contador(contador_actual);
   gtk_window_present(GTK_WINDOW(ventana));
}  /* Al_activar */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_mas / Al_pulsar_menos
 * Propósito:    Callbacks de los botones "+1" y "-1".
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 */
void Al_pulsar_mas(GtkButton *boton, gpointer datos) {
   contador_actual = Incrementar(contador_actual, VALOR_MAXIMO);
   Mostrar_contador(contador_actual);
}  /* Al_pulsar_mas */

void Al_pulsar_menos(GtkButton *boton, gpointer datos) {
   contador_actual = Decrementar(contador_actual, VALOR_MINIMO);
   Mostrar_contador(contador_actual);
}  /* Al_pulsar_menos */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_reiniciar
 * Propósito:    Callback de "Reiniciar": abre la pregunta de
 *               confirmación.
 * Args entrada: boton, datos: los envía GTK (aquí no se usan)
 * Notas:        El botón 0 es "No" y el botón 1 es "Sí".
 */
void Al_pulsar_reiniciar(GtkButton *boton, gpointer datos) {
   const char *botones[] = { "No", "Sí", NULL };
   GtkAlertDialog *dialogo = gtk_alert_dialog_new("¿Reiniciar el contador?");

   gtk_alert_dialog_set_buttons(dialogo, botones);
   gtk_alert_dialog_set_cancel_button(dialogo, 0);
   gtk_alert_dialog_choose(dialogo, GTK_WINDOW(ventana), NULL,
                           Al_responder_reinicio, NULL);
   g_object_unref(dialogo);
}  /* Al_pulsar_reiniciar */


/*-------------------------------------------------------------------
 * Función:      Al_responder_reinicio
 * Propósito:    Recibir la respuesta de la pregunta de confirmación.
 * Args entrada: origen, resultado, datos: los envía GTK
 */
void Al_responder_reinicio(GObject *origen, GAsyncResult *resultado, gpointer datos) {
   int respuesta = gtk_alert_dialog_choose_finish(GTK_ALERT_DIALOG(origen),
                                                  resultado, NULL);
   if (respuesta == 1) {
      contador_actual = 0;
      Mostrar_contador(contador_actual);
   }
}  /* Al_responder_reinicio */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_tecla
 * Propósito:    Atender las teclas ARRIBA, ABAJO y R.
 * Args entrada: tecla: código de la tecla (GDK_KEY_...); el resto los
 *               envía GTK y no se usan
 * Valor retorno: TRUE si la tecla se atendió aquí
 */
gboolean Al_pulsar_tecla(GtkEventControllerKey *control, guint tecla, guint codigo,
                         GdkModifierType modificadores, gpointer datos) {
   if (tecla == GDK_KEY_Up) {
      contador_actual = Incrementar(contador_actual, VALOR_MAXIMO);
   } else if (tecla == GDK_KEY_Down) {
      contador_actual = Decrementar(contador_actual, VALOR_MINIMO);
   } else if (tecla == GDK_KEY_r || tecla == GDK_KEY_R) {
      Al_pulsar_reiniciar(NULL, NULL);
      return TRUE;
   } else {
      return FALSE;                 /* Otra tecla: GTK la maneja */
   }
   Mostrar_contador(contador_actual);
   return TRUE;
}  /* Al_pulsar_tecla */


/*-------------------------------------------------------------------
 * Función:      Al_mover_raton
 * Propósito:    Mostrar la posición del ratón en la barra de estado.
 * Args entrada: x, y: posición del ratón; el resto no se usa
 */
void Al_mover_raton(GtkEventControllerMotion *control, double x, double y,
                    gpointer datos) {
   char texto[64];

   snprintf(texto, sizeof(texto), "Ratón: (%d, %d)", (int) x, (int) y);
   gtk_label_set_text(GTK_LABEL(barra_estado), texto);
}  /* Al_mover_raton */


/*-------------------------------------------------------------------
 * Función:      Mostrar_contador
 * Propósito:    Actualizar el número (verde si es par, rojo si es
 *               impar) y el texto de la paridad.
 * Args entrada: valor: valor del contador
 */
void Mostrar_contador(int valor) {
   char marcado[128];

   snprintf(marcado, sizeof(marcado),
            "<span size='60pt' weight='bold' foreground='%s'>%d</span>",
            Es_par(valor) ? "#008000" : "#a00000", valor);
   gtk_label_set_markup(GTK_LABEL(etiqueta_valor), marcado);
   gtk_label_set_text(GTK_LABEL(etiqueta_paridad), Es_par(valor) ? "(par)" : "(impar)");
}  /* Mostrar_contador */
