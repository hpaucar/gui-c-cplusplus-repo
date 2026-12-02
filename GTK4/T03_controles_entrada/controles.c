/* Archivo:   controles.c
 *
 * Propósito: Conocer los widgets de entrada de GTK4. El panel de la
 *            izquierda tiene controles (GtkEntry, GtkScale,
 *            GtkSpinButton, GtkDropDown, GtkCheckButton,
 *            GtkToggleButton) y el panel de la derecha (GtkDrawingArea)
 *            dibuja una figura que cambia según los valores elegidos.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -o controles controles.c $(pkg-config --cflags --libs gtk4) -lm
 *            Windows (PowerShell, GTK4 instalado con MSYS2 en C:\msys64):
 *               $gtk = (pkg-config --cflags --libs gtk4) -split ' '
 *               gcc -Wall -o controles.exe controles.c $gtk
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./controles
 *            Windows: .\controles.exe
 *
 * Entrada:   Texto, tamaño, número de lados, color, relleno y fondo.
 * Salida:    Una vista previa de la figura con el texto escrito.
 *
 * Notas:
 * 1.  Todo el estado de la pantalla se guarda en un struct Estado
 *     (variable global "estado").
 * 2.  Cuando cambia cualquier control, GTK llama a Al_cambiar, que:
 *        estado = Leer_controles();       (devuelve un struct)
 *        Mostrar_vista_previa(estado);    (recibe el struct por valor)
 * 3.  GtkDrawingArea pinta con una función nuestra (Dibujar_figura)
 *     que se registra con gtk_drawing_area_set_draw_func. Para pintar
 *     se usa la biblioteca cairo (cairo_move_to, cairo_line_to, ...).
 * 4.  Color_elegido devuelve un struct Color (rojo, verde, azul entre
 *     0 y 1) por valor.
 */
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <gtk/gtk.h>

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450
#define TAM_TEXTO     32

typedef struct {
   char texto[TAM_TEXTO];   /* Texto que se muestra bajo la figura */
   int  radio;              /* Tamaño de la figura                 */
   int  lados;              /* Número de lados                     */
   int  indice_color;       /* 0 azul, 1 rojo, 2 verde, 3 naranja  */
   bool relleno;            /* Figura rellena o solo borde         */
   bool modo_oscuro;        /* Fondo oscuro o claro                */
} Estado;

typedef struct {
   double rojo, verde, azul;   /* Cada componente entre 0.0 y 1.0 */
} Color;

/* Variables globales: estado y widgets */
Estado     estado;
GtkWidget *entrada_texto;
GtkWidget *deslizador_radio;
GtkWidget *selector_lados;
GtkWidget *selector_color;
GtkWidget *casilla_relleno;
GtkWidget *boton_fondo;
GtkWidget *vista;

/* Prototipos */
void   Al_activar(GtkApplication *app, gpointer datos);
void   Al_cambiar(GtkWidget *control, gpointer datos);
void   Al_cambiar_color(GObject *control, GParamSpec *propiedad, gpointer datos);
Estado Leer_controles(void);
void   Mostrar_vista_previa(Estado e);
void   Dibujar_figura(GtkDrawingArea *area, cairo_t *cr, int ancho, int alto,
                      gpointer datos);
Color  Color_elegido(int indice);
void   Agregar_titulo(GtkWidget *caja, const char texto[]);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   GtkApplication *app;
   int resultado;

   app = gtk_application_new("pe.edu.unmsm.fisi.t03", G_APPLICATION_DEFAULT_FLAGS);
   g_signal_connect(app, "activate", G_CALLBACK(Al_activar), NULL);
   resultado = g_application_run(G_APPLICATION(app), argc, argv);
   g_object_unref(app);
   return resultado;
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Al_activar
 * Propósito:    Crear la ventana: controles a la izquierda y vista
 *               previa a la derecha.
 * Args entrada: app:   la aplicación (la envía GTK)
 *               datos: no se usa
 */
void Al_activar(GtkApplication *app, gpointer datos) {
   const char *colores[] = { "Azul", "Rojo", "Verde", "Naranja", NULL };
   GtkWidget *ventana, *fila, *marco, *caja;

   ventana = gtk_application_window_new(app);
   gtk_window_set_title(GTK_WINDOW(ventana), "T03 - Controles de entrada");
   gtk_window_set_default_size(GTK_WINDOW(ventana), ANCHO_VENTANA, ALTO_VENTANA);

   fila = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 20);
   gtk_widget_set_margin_start(fila, 20);
   gtk_widget_set_margin_end(fila, 20);
   gtk_widget_set_margin_top(fila, 20);
   gtk_widget_set_margin_bottom(fila, 20);
   gtk_window_set_child(GTK_WINDOW(ventana), fila);

   /* ---- Panel izquierdo: controles ---- */
   marco = gtk_frame_new("Controles");
   gtk_widget_set_size_request(marco, 320, -1);
   gtk_box_append(GTK_BOX(fila), marco);

   caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
   gtk_widget_set_margin_start(caja, 15);
   gtk_widget_set_margin_end(caja, 15);
   gtk_widget_set_margin_top(caja, 10);
   gtk_frame_set_child(GTK_FRAME(marco), caja);

   Agregar_titulo(caja, "Texto (GtkEntry):");
   entrada_texto = gtk_entry_new();
   gtk_entry_set_max_length(GTK_ENTRY(entrada_texto), TAM_TEXTO - 1);
   gtk_editable_set_text(GTK_EDITABLE(entrada_texto), "GTK4");
   g_signal_connect(entrada_texto, "changed", G_CALLBACK(Al_cambiar), NULL);
   gtk_box_append(GTK_BOX(caja), entrada_texto);

   Agregar_titulo(caja, "Tamaño (GtkScale):");
   deslizador_radio = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 20, 120, 1);
   gtk_scale_set_draw_value(GTK_SCALE(deslizador_radio), TRUE);
   gtk_range_set_value(GTK_RANGE(deslizador_radio), 80);
   g_signal_connect(deslizador_radio, "value-changed", G_CALLBACK(Al_cambiar), NULL);
   gtk_box_append(GTK_BOX(caja), deslizador_radio);

   Agregar_titulo(caja, "Lados (GtkSpinButton):");
   selector_lados = gtk_spin_button_new_with_range(3, 12, 1);
   gtk_spin_button_set_value(GTK_SPIN_BUTTON(selector_lados), 6);
   g_signal_connect(selector_lados, "value-changed", G_CALLBACK(Al_cambiar), NULL);
   gtk_box_append(GTK_BOX(caja), selector_lados);

   Agregar_titulo(caja, "Color (GtkDropDown):");
   selector_color = gtk_drop_down_new_from_strings(colores);
   g_signal_connect(selector_color, "notify::selected", G_CALLBACK(Al_cambiar_color), NULL);
   gtk_box_append(GTK_BOX(caja), selector_color);

   casilla_relleno = gtk_check_button_new_with_label("Relleno (GtkCheckButton)");
   gtk_check_button_set_active(GTK_CHECK_BUTTON(casilla_relleno), TRUE);
   gtk_widget_set_margin_top(casilla_relleno, 10);
   g_signal_connect(casilla_relleno, "toggled", G_CALLBACK(Al_cambiar), NULL);
   gtk_box_append(GTK_BOX(caja), casilla_relleno);

   boton_fondo = gtk_toggle_button_new_with_label("Fondo claro (GtkToggleButton)");
   gtk_widget_set_margin_top(boton_fondo, 10);
   g_signal_connect(boton_fondo, "toggled", G_CALLBACK(Al_cambiar), NULL);
   gtk_box_append(GTK_BOX(caja), boton_fondo);

   /* ---- Panel derecho: vista previa ---- */
   vista = gtk_drawing_area_new();
   gtk_widget_set_hexpand(vista, TRUE);
   gtk_widget_set_vexpand(vista, TRUE);
   gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(vista), Dibujar_figura, NULL, NULL);
   gtk_box_append(GTK_BOX(fila), vista);

   estado = Leer_controles();
   Mostrar_vista_previa(estado);
   gtk_window_present(GTK_WINDOW(ventana));
}  /* Al_activar */


/*-------------------------------------------------------------------
 * Función:      Agregar_titulo
 * Propósito:    Agregar una etiqueta alineada a la izquierda.
 * Args entrada: caja:  caja vertical donde se agrega (manejador GTK)
 *               texto: texto de la etiqueta
 */
void Agregar_titulo(GtkWidget *caja, const char texto[]) {
   GtkWidget *etiqueta = gtk_label_new(texto);

   gtk_label_set_xalign(GTK_LABEL(etiqueta), 0.0f);
   gtk_widget_set_margin_top(etiqueta, 6);
   gtk_box_append(GTK_BOX(caja), etiqueta);
}  /* Agregar_titulo */


/*-------------------------------------------------------------------
 * Función:      Al_cambiar
 * Propósito:    Callback de los controles: lee los valores y actualiza
 *               la vista previa.
 * Args entrada: control, datos: los envía GTK (aquí no se usan)
 */
void Al_cambiar(GtkWidget *control, gpointer datos) {
   estado = Leer_controles();
   Mostrar_vista_previa(estado);
}  /* Al_cambiar */


/*-------------------------------------------------------------------
 * Función:      Al_cambiar_color
 * Propósito:    Callback del GtkDropDown. Su señal "notify::selected"
 *               envía tres argumentos, por eso tiene su propia función.
 * Args entrada: control, propiedad, datos: los envía GTK (no se usan)
 */
void Al_cambiar_color(GObject *control, GParamSpec *propiedad, gpointer datos) {
   Al_cambiar(NULL, NULL);
}  /* Al_cambiar_color */


/*-------------------------------------------------------------------
 * Función:      Leer_controles
 * Propósito:    Leer el valor de cada control y guardarlo en un struct.
 * Valor retorno: el estado leído
 */
Estado Leer_controles(void) {
   Estado e;

   snprintf(e.texto, TAM_TEXTO, "%s", gtk_editable_get_text(GTK_EDITABLE(entrada_texto)));
   e.radio        = (int) gtk_range_get_value(GTK_RANGE(deslizador_radio));
   e.lados        = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(selector_lados));
   e.indice_color = (int) gtk_drop_down_get_selected(GTK_DROP_DOWN(selector_color));
   e.relleno      = gtk_check_button_get_active(GTK_CHECK_BUTTON(casilla_relleno));
   e.modo_oscuro  = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(boton_fondo));
   return e;
}  /* Leer_controles */


/*-------------------------------------------------------------------
 * Función:      Mostrar_vista_previa
 * Propósito:    Cambiar el texto del botón de fondo y pedir que la
 *               vista previa se vuelva a dibujar.
 * Args entrada: e: copia del estado
 */
void Mostrar_vista_previa(Estado e) {
   gtk_button_set_label(GTK_BUTTON(boton_fondo),
                        e.modo_oscuro ? "Fondo oscuro (GtkToggleButton)"
                                      : "Fondo claro (GtkToggleButton)");
   gtk_widget_queue_draw(vista);     /* GTK llamará a Dibujar_figura */
}  /* Mostrar_vista_previa */


/*-------------------------------------------------------------------
 * Función:      Dibujar_figura
 * Propósito:    Pintar el fondo, el polígono y el texto.
 * Args entrada: cr:          "pincel" de cairo (lo envía GTK)
 *               ancho, alto: tamaño del área de dibujo
 *               area, datos: los envía GTK (no se usan)
 * Notas:        El encabezado lo fija GTK. Los valores de la figura se
 *               toman de la variable global "estado".
 */
void Dibujar_figura(GtkDrawingArea *area, cairo_t *cr, int ancho, int alto,
                    gpointer datos) {
   double centro_x = ancho / 2.0;
   double centro_y = 190.0;
   double letra    = estado.modo_oscuro ? 1.0 : 0.0;   /* Blanco o negro */
   double angulo;
   Color  color = Color_elegido(estado.indice_color);
   cairo_text_extents_t medida;
   int    i;

   /* Fondo */
   if (estado.modo_oscuro) cairo_set_source_rgb(cr, 0.31, 0.31, 0.31);
   else                    cairo_set_source_rgb(cr, 0.78, 0.78, 0.78);
   cairo_paint(cr);

   /* Título */
   cairo_set_source_rgb(cr, letra, letra, letra);
   cairo_set_font_size(cr, 20);
   cairo_move_to(cr, 10, 30);
   cairo_show_text(cr, "Vista previa");

   /* Polígono: un vértice por cada lado. cairo_new_path empieza un
      trazo nuevo, sin unirlo con el texto anterior. */
   cairo_set_source_rgb(cr, color.rojo, color.verde, color.azul);
   cairo_new_path(cr);
   for (i = 0; i < estado.lados; i++) {
      angulo = 2.0 * G_PI * i / estado.lados;
      cairo_line_to(cr, centro_x + estado.radio * cos(angulo),
                        centro_y + estado.radio * sin(angulo));
   }
   cairo_close_path(cr);
   if (estado.relleno) {
      cairo_fill(cr);
   } else {
      cairo_set_line_width(cr, 4);
      cairo_stroke(cr);
   }

   /* Texto centrado bajo la figura */
   cairo_set_source_rgb(cr, letra, letra, letra);
   cairo_set_font_size(cr, 24);
   cairo_text_extents(cr, estado.texto, &medida);
   cairo_move_to(cr, centro_x - medida.width / 2, alto - 40);
   cairo_show_text(cr, estado.texto);
}  /* Dibujar_figura */


/*-------------------------------------------------------------------
 * Función:      Color_elegido
 * Propósito:    Traducir la opción del GtkDropDown a un Color.
 * Args entrada: indice: 0 = azul, 1 = rojo, 2 = verde, 3 = naranja
 * Valor retorno: el Color correspondiente
 */
Color Color_elegido(int indice) {
   Color c;

   switch (indice) {
      case 1:  c.rojo = 0.90; c.verde = 0.16; c.azul = 0.22; break;
      case 2:  c.rojo = 0.00; c.verde = 0.46; c.azul = 0.17; break;
      case 3:  c.rojo = 1.00; c.verde = 0.63; c.azul = 0.00; break;
      default: c.rojo = 0.00; c.verde = 0.47; c.azul = 0.95; break;
   }
   return c;
}  /* Color_elegido */
