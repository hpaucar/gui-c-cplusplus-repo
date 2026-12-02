/* Archivo:   controles.cxx
 *
 * Propósito: Conocer los widgets de entrada de FLTK. El panel de la
 *            izquierda tiene controles (Fl_Input, Fl_Hor_Value_Slider,
 *            Fl_Spinner, Fl_Choice, Fl_Check_Button, Fl_Toggle_Button)
 *            y el panel de la derecha dibuja una figura que cambia según
 *            los valores elegidos.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               g++ -Wall -o controles controles.cxx $(fltk-config --cxxflags --ldflags)
 *            Windows (PowerShell, FLTK instalado con MSYS2 en C:\msys64):
 *               g++ -Wall -o controles.exe controles.cxx -mwindows -lfltk `
 *                   -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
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
 * 2.  Cuando cambia cualquier control, FLTK llama a Al_cambiar, que:
 *        estado = Leer_controles();       (devuelve un struct)
 *        Mostrar_vista_previa(estado);    (recibe el struct por valor)
 * 3.  Para dibujar la figura SIN crear clases se registra una función
 *     nuestra como "tipo de caja" (boxtype) con Fl::set_boxtype. FLTK
 *     llama a Dibujar_figura cada vez que debe pintar la vista previa.
 * 4.  Las funciones fl_color, fl_begin_polygon, fl_vertex, ... dibujan
 *     dentro de la ventana.
 */
#include <math.h>
#include <stdio.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Hor_Value_Slider.H>
#include <FL/Fl_Spinner.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Toggle_Button.H>
#include <FL/fl_draw.H>

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450
#define TAM_TEXTO     32
#define PI            3.14159265358979

/* Tipo de caja propio para la vista previa */
#define CAJA_FIGURA   FL_FREE_BOXTYPE

typedef struct {
   char texto[TAM_TEXTO];   /* Texto que se muestra bajo la figura */
   int  radio;              /* Tamaño de la figura                 */
   int  lados;              /* Número de lados                     */
   int  indice_color;       /* 0 azul, 1 rojo, 2 verde, 3 naranja  */
   bool relleno;            /* Figura rellena o solo borde         */
   bool modo_oscuro;        /* Fondo oscuro o claro                */
} Estado;

/* Variables globales: estado y widgets */
Estado               estado;
Fl_Input            *entrada_texto;
Fl_Hor_Value_Slider *deslizador_radio;
Fl_Spinner          *selector_lados;
Fl_Choice           *selector_color;
Fl_Check_Button     *casilla_relleno;
Fl_Toggle_Button    *boton_fondo;
Fl_Box              *vista;

/* Prototipos */
Estado   Leer_controles(void);
void     Mostrar_vista_previa(Estado e);
Fl_Color Color_elegido(int indice);
void     Al_cambiar(Fl_Widget *w, void *datos);
void     Dibujar_figura(int x, int y, int ancho, int alto, Fl_Color c);
void     Crear_controles(void);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   Fl_Window *ventana = new Fl_Window(ANCHO_VENTANA, ALTO_VENTANA,
                                      "T03 - Controles de entrada");

   Fl::set_boxtype(CAJA_FIGURA, Dibujar_figura, 0, 0, 0, 0);

   Crear_controles();

   vista = new Fl_Box(360, 20, 420, 410, "");
   vista->box(CAJA_FIGURA);
   vista->align(FL_ALIGN_BOTTOM | FL_ALIGN_INSIDE);
   vista->labelsize(24);

   estado = Leer_controles();
   Mostrar_vista_previa(estado);

   ventana->end();
   ventana->show(argc, argv);
   return Fl::run();
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Crear_controles
 * Propósito:    Crear el panel de controles con sus valores iniciales.
 */
void Crear_controles(void) {
   Fl_Box *marco = new Fl_Box(20, 20, 320, 410, "Controles");
   marco->box(FL_ENGRAVED_FRAME);
   marco->align(FL_ALIGN_TOP_LEFT | FL_ALIGN_INSIDE);

   entrada_texto = new Fl_Input(40, 70, 280, 30, "Texto (Fl_Input):");
   entrada_texto->align(FL_ALIGN_TOP_LEFT);
   entrada_texto->value("FLTK");
   entrada_texto->maximum_size(TAM_TEXTO - 1);
   entrada_texto->when(FL_WHEN_CHANGED);     /* Avisa en cada tecla */
   entrada_texto->callback(Al_cambiar);

   deslizador_radio = new Fl_Hor_Value_Slider(40, 130, 280, 25,
                                              "Tamaño (Fl_Hor_Value_Slider):");
   deslizador_radio->align(FL_ALIGN_TOP_LEFT);
   deslizador_radio->bounds(20, 120);
   deslizador_radio->step(1);
   deslizador_radio->value(80);
   deslizador_radio->callback(Al_cambiar);

   selector_lados = new Fl_Spinner(40, 185, 280, 30, "Lados (Fl_Spinner):");
   selector_lados->align(FL_ALIGN_TOP_LEFT);
   selector_lados->minimum(3);
   selector_lados->maximum(12);
   selector_lados->value(6);
   selector_lados->callback(Al_cambiar);

   selector_color = new Fl_Choice(40, 245, 280, 30, "Color (Fl_Choice):");
   selector_color->align(FL_ALIGN_TOP_LEFT);
   selector_color->add("Azul|Rojo|Verde|Naranja");
   selector_color->value(0);
   selector_color->callback(Al_cambiar);

   casilla_relleno = new Fl_Check_Button(40, 295, 280, 30, "Relleno (Fl_Check_Button)");
   casilla_relleno->value(1);
   casilla_relleno->callback(Al_cambiar);

   boton_fondo = new Fl_Toggle_Button(40, 350, 280, 40, "Fondo oscuro (Fl_Toggle_Button)");
   boton_fondo->callback(Al_cambiar);
}  /* Crear_controles */


/*-------------------------------------------------------------------
 * Función:      Al_cambiar
 * Propósito:    Callback de todos los controles: lee los valores y
 *               actualiza la vista previa.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_cambiar(Fl_Widget *w, void *datos) {
   estado = Leer_controles();
   Mostrar_vista_previa(estado);
}  /* Al_cambiar */


/*-------------------------------------------------------------------
 * Función:      Leer_controles
 * Propósito:    Leer el valor de cada control y guardarlo en un struct.
 * Valor retorno: el estado leído
 */
Estado Leer_controles(void) {
   Estado e;

   snprintf(e.texto, TAM_TEXTO, "%s", entrada_texto->value());
   e.radio        = (int) deslizador_radio->value();
   e.lados        = (int) selector_lados->value();
   e.indice_color = selector_color->value();
   e.relleno      = casilla_relleno->value() == 1;
   e.modo_oscuro  = boton_fondo->value() == 1;
   return e;
}  /* Leer_controles */


/*-------------------------------------------------------------------
 * Función:      Mostrar_vista_previa
 * Propósito:    Poner el texto y los colores de la vista previa y
 *               pedir que se vuelva a dibujar.
 * Args entrada: e: copia del estado
 */
void Mostrar_vista_previa(Estado e) {
   vista->copy_label(e.texto);
   vista->labelcolor(e.modo_oscuro ? FL_WHITE : FL_BLACK);
   vista->redraw();       /* FLTK llamará a Dibujar_figura */
}  /* Mostrar_vista_previa */


/*-------------------------------------------------------------------
 * Función:      Dibujar_figura
 * Propósito:    Pintar el fondo y el polígono de la vista previa.
 * Args entrada: x, y, ancho, alto: rectángulo que se pinta
 *               c: color de la caja (no se usa)
 * Notas:        El encabezado lo fija FLTK (tipo de caja). Los valores
 *               de la figura se toman de la variable global "estado".
 */
void Dibujar_figura(int x, int y, int ancho, int alto, Fl_Color c) {
   int    centro_x = x + ancho / 2;
   int    centro_y = y + 190;
   int    i;
   double angulo;

   fl_color(estado.modo_oscuro ? FL_DARK3 : FL_LIGHT1);
   fl_rectf(x, y, ancho, alto);

   fl_color(estado.modo_oscuro ? FL_WHITE : FL_BLACK);
   fl_font(FL_HELVETICA, 20);
   fl_draw("Vista previa", x + 10, y + 30);

   fl_color(Color_elegido(estado.indice_color));
   if (estado.relleno) {
      fl_begin_polygon();
   } else {
      fl_line_style(FL_SOLID, 4);
      fl_begin_loop();
   }
   for (i = 0; i < estado.lados; i++) {
      angulo = 2.0 * PI * i / estado.lados;
      fl_vertex(centro_x + estado.radio * cos(angulo),
                centro_y + estado.radio * sin(angulo));
   }
   if (estado.relleno) {
      fl_end_polygon();
   } else {
      fl_end_loop();
      fl_line_style(0);     /* Volver a la línea normal */
   }
}  /* Dibujar_figura */


/*-------------------------------------------------------------------
 * Función:      Color_elegido
 * Propósito:    Traducir la opción del Fl_Choice a un color de FLTK.
 * Args entrada: indice: 0 = azul, 1 = rojo, 2 = verde, 3 = naranja
 * Valor retorno: el color correspondiente
 */
Fl_Color Color_elegido(int indice) {
   switch (indice) {
      case 1:  return FL_RED;
      case 2:  return FL_DARK_GREEN;
      case 3:  return fl_rgb_color(255, 161, 0);
      default: return FL_BLUE;
   }
}  /* Color_elegido */
