/* Archivo:   hola_mundo.cpp
 *
 * Propósito: Primer programa con FLTK. Abre una ventana con el texto
 *            "¡Hola Mundo!", una etiqueta (Fl_Box) y un botón
 *            (Fl_Button) que muestra u oculta un saludo.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               g++ -Wall -o hola_mundo hola_mundo.cpp $(fltk-config --cxxflags --ldflags)
 *            Windows (PowerShell, FLTK instalado con MSYS2 en C:\msys64):
 *               g++ -Wall -o hola_mundo.exe hola_mundo.cpp -mwindows -lfltk `
 *                   -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./hola_mundo
 *            Windows: .\hola_mundo.exe
 *
 * Entrada:   Clic del ratón sobre el botón "Saludar".
 * Salida:    Una ventana de 800x450 con texto y un botón.
 *
 * Notas:
 * 1.  FLTK es una biblioteca de C++. Este programa se escribe en estilo
 *     ESTRUCTURADO: funciones, variables y struct, sin clases propias.
 * 2.  Todo programa FLTK sigue el mismo esquema:
 *        crear la ventana -> crear los widgets -> end() -> show() -> Fl::run()
 *     Fl::run() se queda esperando eventos hasta que se cierra la ventana.
 * 3.  "new Fl_Button(x, y, ancho, alto, texto)" crea un widget y devuelve
 *     su manejador. Con ese manejador se le dan órdenes:
 *        boton->callback(Al_pulsar_saludar);
 *     Es la forma de trabajar de FLTK; nuestras funciones no usan punteros.
 * 4.  Un "callback" es una función nuestra que FLTK llama cuando ocurre
 *     un evento (por ejemplo, un clic). Su encabezado lo fija FLTK:
 *        void Nombre(Fl_Widget *w, void *datos)
 * 5.  Como FLTK llama a los callbacks, el estado del programa se guarda
 *     en variables globales.
 */
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450

/* Variables globales: estado del programa y widgets que cambian */
bool    mostrar_saludo = false;
Fl_Box *caja_saludo;

/* Prototipos */
void Al_pulsar_saludar(Fl_Widget *w, void *datos);
void Mostrar_saludo(bool visible);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   Fl_Window *ventana = new Fl_Window(ANCHO_VENTANA, ALTO_VENTANA,
                                      "T01 - Hola Mundo con FLTK");

   Fl_Box *titulo = new Fl_Box(200, 60, 400, 60, "¡Hola Mundo!");
   titulo->labelsize(40);
   titulo->labelcolor(FL_DARK_BLUE);
   titulo->labelfont(FL_BOLD);

   new Fl_Box(200, 140, 400, 30, "Esta etiqueta es un Fl_Box de FLTK");

   Fl_Button *boton = new Fl_Button(325, 200, 150, 40, "Saludar");
   boton->callback(Al_pulsar_saludar);

   caja_saludo = new Fl_Box(220, 280, 360, 50, "Bienvenido a San Marcos - FISI");
   caja_saludo->box(FL_FLAT_BOX);
   caja_saludo->color(fl_rgb_color(102, 191, 255));
   caja_saludo->labelsize(20);
   Mostrar_saludo(mostrar_saludo);

   ventana->end();            /* Ya no se agregan más widgets */
   ventana->show(argc, argv);
   return Fl::run();          /* Ciclo de eventos */
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_saludar
 * Propósito:    Callback del botón "Saludar": alterna el saludo.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_pulsar_saludar(Fl_Widget *w, void *datos) {
   mostrar_saludo = !mostrar_saludo;      /* Alterna true/false */
   Mostrar_saludo(mostrar_saludo);
}  /* Al_pulsar_saludar */


/*-------------------------------------------------------------------
 * Función:      Mostrar_saludo
 * Propósito:    Mostrar u ocultar la caja del saludo.
 * Args entrada: visible: true para mostrar, false para ocultar
 */
void Mostrar_saludo(bool visible) {
   if (visible)
      caja_saludo->show();
   else
      caja_saludo->hide();
}  /* Mostrar_saludo */
