/* Archivo:   contador.cpp
 *
 * Propósito: Manejar eventos con botones de FLTK y con el teclado.
 *            Un contador entero se modifica con los botones "+1", "-1"
 *            y "Reiniciar", o con las teclas ARRIBA, ABAJO y R. Antes de
 *            reiniciar se pide confirmación con fl_choice.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               g++ -Wall -o contador contador.cpp $(fltk-config --cxxflags --ldflags)
 *            Windows (PowerShell, FLTK instalado con MSYS2 en C:\msys64):
 *               g++ -Wall -o contador.exe contador.cpp -mwindows -lfltk `
 *                   -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./contador
 *            Windows: .\contador.exe
 *
 * Entrada:   Clics en los botones; teclas ARRIBA, ABAJO y R.
 * Salida:    El valor del contador, su paridad y el último evento.
 *
 * Notas:
 * 1.  Las funciones de lógica reciben los argumentos POR VALOR y
 *     DEVUELVEN el resultado:
 *        contador_actual = Incrementar(contador_actual, VALOR_MAXIMO);
 * 2.  El teclado se maneja con "atajos" (shortcut): al pulsar la tecla
 *     ARRIBA, FLTK actúa como si se hiciera clic en el botón "+1".
 * 3.  Fl::event() dice qué evento llamó al callback: FL_SHORTCUT si fue
 *     una tecla, o un evento de ratón si fue un clic.
 * 4.  fl_choice muestra una ventana de pregunta y espera la respuesta.
 *     Devuelve 0, 1 o 2 según el botón pulsado.
 * 5.  copy_label guarda una COPIA del texto de la etiqueta. Se usa
 *     cuando el texto se arma en un arreglo que luego cambia.
 */
#include <stdio.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450
#define VALOR_MINIMO  0
#define VALOR_MAXIMO  100

/* Variables globales: estado del programa y widgets que cambian */
int     contador_actual = 0;   /* Valor del contador */
Fl_Box *caja_valor;
Fl_Box *caja_paridad;
Fl_Box *barra_estado;

/* Prototipos: lógica */
int  Incrementar(int contador, int maximo);
int  Decrementar(int contador, int minimo);
bool Es_par(int valor);

/* Prototipos: interfaz */
void Al_pulsar_mas(Fl_Widget *w, void *datos);
void Al_pulsar_menos(Fl_Widget *w, void *datos);
void Al_pulsar_reiniciar(Fl_Widget *w, void *datos);
void Mostrar_contador(int valor, const char evento[]);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   Fl_Window *ventana = new Fl_Window(ANCHO_VENTANA, ALTO_VENTANA,
                                      "T02 - Botones y eventos");

   Fl_Box *titulo = new Fl_Box(200, 20, 400, 50, "Contador con eventos");
   titulo->labelsize(32);
   titulo->labelcolor(FL_DARK_BLUE);

   caja_valor = new Fl_Box(300, 80, 200, 100);
   caja_valor->labelsize(80);
   caja_valor->labelfont(FL_BOLD);

   caja_paridad = new Fl_Box(300, 180, 200, 30);

   Fl_Button *menos = new Fl_Button(180, 240, 120, 50, "-1");
   menos->callback(Al_pulsar_menos);
   menos->shortcut(FL_Down);                 /* Tecla ABAJO */

   Fl_Button *reiniciar = new Fl_Button(340, 240, 120, 50, "Reiniciar");
   reiniciar->callback(Al_pulsar_reiniciar);
   reiniciar->shortcut('r');                 /* Tecla R */

   Fl_Button *mas = new Fl_Button(500, 240, 120, 50, "+1");
   mas->callback(Al_pulsar_mas);
   mas->shortcut(FL_Up);                     /* Tecla ARRIBA */

   new Fl_Box(150, 320, 500, 30, "Teclado: ARRIBA = +1, ABAJO = -1, R = reiniciar");

   barra_estado = new Fl_Box(0, ALTO_VENTANA - 30, ANCHO_VENTANA, 30);
   barra_estado->box(FL_THIN_UP_BOX);
   barra_estado->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);

   Mostrar_contador(contador_actual, "(ninguno)");

   ventana->end();
   ventana->show(argc, argv);
   return Fl::run();
}  /* main */


/*===================================================================
 * LÓGICA: no usa FLTK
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
 * INTERFAZ: usa FLTK
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Al_pulsar_mas
 * Propósito:    Callback del botón "+1" (clic o tecla ARRIBA).
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_pulsar_mas(Fl_Widget *w, void *datos) {
   contador_actual = Incrementar(contador_actual, VALOR_MAXIMO);
   Mostrar_contador(contador_actual, Fl::event() == FL_SHORTCUT ? "tecla ARRIBA" : "clic en +1");
}  /* Al_pulsar_mas */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_menos
 * Propósito:    Callback del botón "-1" (clic o tecla ABAJO).
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_pulsar_menos(Fl_Widget *w, void *datos) {
   contador_actual = Decrementar(contador_actual, VALOR_MINIMO);
   Mostrar_contador(contador_actual, Fl::event() == FL_SHORTCUT ? "tecla ABAJO" : "clic en -1");
}  /* Al_pulsar_menos */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_reiniciar
 * Propósito:    Callback del botón "Reiniciar": pide confirmación y
 *               pone el contador en cero.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 * Notas:        fl_choice devuelve 0 para el primer botón ("No") y 1
 *               para el segundo ("Sí").
 */
void Al_pulsar_reiniciar(Fl_Widget *w, void *datos) {
   int respuesta = fl_choice("¿Reiniciar el contador?", "No", "Sí", NULL);

   if (respuesta == 1) {
      contador_actual = 0;
      Mostrar_contador(contador_actual, "contador reiniciado");
   }
}  /* Al_pulsar_reiniciar */


/*-------------------------------------------------------------------
 * Función:      Mostrar_contador
 * Propósito:    Actualizar el número, la paridad y la barra de estado.
 * Args entrada: valor:  valor del contador
 *               evento: descripción del último evento
 */
void Mostrar_contador(int valor, const char evento[]) {
   char texto[64];

   snprintf(texto, sizeof(texto), "%d", valor);
   caja_valor->copy_label(texto);
   caja_valor->labelcolor(Es_par(valor) ? FL_DARK_GREEN : FL_DARK_RED);

   caja_paridad->label(Es_par(valor) ? "(par)" : "(impar)");

   snprintf(texto, sizeof(texto), "Último evento: %s", evento);
   barra_estado->copy_label(texto);

   caja_valor->redraw();       /* Volver a dibujar con el nuevo color */
}  /* Mostrar_contador */
