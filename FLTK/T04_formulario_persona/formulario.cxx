/* Archivo:   formulario.cxx
 *
 * Propósito: Formulario para capturar los datos de UNA persona
 *            (nombre, edad, teléfono y dirección) con widgets de FLTK.
 *            Al pulsar "Guardar" se validan los datos y, si son
 *            correctos, se muestran en una ficha a la derecha. Es el
 *            paso previo a la mini agenda (T05).
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               g++ -Wall -o formulario formulario.cxx $(fltk-config --cxxflags --ldflags)
 *            Windows (PowerShell, FLTK instalado con MSYS2 en C:\msys64):
 *               g++ -Wall -o formulario.exe formulario.cxx -mwindows -lfltk `
 *                   -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./formulario
 *            Windows: .\formulario.exe
 *
 * Entrada:   Los cuatro campos del formulario.
 * Salida:    La ficha de la persona guardada o un mensaje de error.
 *
 * Notas:
 * 1.  La LÓGICA (Persona_vacia, Persona_validar, Es_telefono) es la
 *     misma que en la versión raylib: no usa FLTK.
 * 2.  Todas nuestras funciones reciben valores y devuelven resultados:
 *        Persona p = Leer_formulario();
 *        resultado = Persona_validar(p);
 *        Mostrar_ficha(p);
 * 3.  Fl_Input guarda su propio texto. value() lo devuelve y value(...)
 *     lo cambia. Fl_Int_Input solo acepta dígitos.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Int_Input.H>
#include <FL/Fl_Button.H>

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

/* Variables globales: widgets */
Fl_Input     *entrada_nombre;
Fl_Int_Input *entrada_edad;
Fl_Input     *entrada_telefono;
Fl_Input     *entrada_direccion;
Fl_Box       *ficha[4];          /* Una línea por campo */
Fl_Box       *caja_mensaje;

/* Prototipos: lógica */
Persona Persona_vacia(void);
int     Persona_validar(Persona p);
bool    Es_telefono(const char texto[]);

/* Prototipos: interfaz */
void    Crear_formulario(void);
void    Crear_ficha(void);
Persona Leer_formulario(void);
void    Escribir_formulario(Persona p);
void    Mostrar_ficha(Persona p);
void    Mostrar_mensaje(const char texto[], Fl_Color color);
void    Al_pulsar_guardar(Fl_Widget *w, void *datos);
void    Al_pulsar_limpiar(Fl_Widget *w, void *datos);

/*-------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
   Fl_Window *ventana = new Fl_Window(ANCHO_VENTANA, ALTO_VENTANA,
                                      "T04 - Formulario de una persona");
   Crear_formulario();
   Crear_ficha();

   Fl_Button *guardar = new Fl_Button(30, 330, 150, 40, "Guardar");
   guardar->callback(Al_pulsar_guardar);
   Fl_Button *limpiar = new Fl_Button(200, 330, 150, 40, "Limpiar");
   limpiar->callback(Al_pulsar_limpiar);

   caja_mensaje = new Fl_Box(30, 385, 740, 30);
   caja_mensaje->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
   Mostrar_mensaje("Complete los datos y pulse Guardar", FL_DARK3);

   ventana->end();
   ventana->show(argc, argv);
   return Fl::run();
}  /* main */


/*===================================================================
 * LÓGICA: no usa FLTK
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
 * INTERFAZ: usa FLTK
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Crear_formulario
 * Propósito:    Crear el marco y los cuatro campos del formulario.
 */
void Crear_formulario(void) {
   Fl_Box *marco = new Fl_Box(20, 20, 360, 295, "Datos de la persona");
   marco->box(FL_ENGRAVED_FRAME);
   marco->align(FL_ALIGN_TOP_LEFT | FL_ALIGN_INSIDE);

   entrada_nombre = new Fl_Input(40, 70, 320, 30, "Nombre:");
   entrada_nombre->align(FL_ALIGN_TOP_LEFT);
   entrada_nombre->maximum_size(TAM_NOMBRE - 1);

   entrada_edad = new Fl_Int_Input(40, 130, 100, 30, "Edad:");
   entrada_edad->align(FL_ALIGN_TOP_LEFT);
   entrada_edad->maximum_size(3);

   entrada_telefono = new Fl_Input(40, 190, 320, 30, "Teléfono:");
   entrada_telefono->align(FL_ALIGN_TOP_LEFT);
   entrada_telefono->maximum_size(TAM_TELEFONO - 1);

   entrada_direccion = new Fl_Input(40, 250, 320, 30, "Dirección:");
   entrada_direccion->align(FL_ALIGN_TOP_LEFT);
   entrada_direccion->maximum_size(TAM_DIRECCION - 1);
}  /* Crear_formulario */


/*-------------------------------------------------------------------
 * Función:      Crear_ficha
 * Propósito:    Crear el panel de la derecha con cuatro líneas vacías.
 */
void Crear_ficha(void) {
   int i;
   Fl_Box *panel = new Fl_Box(410, 20, 370, 295, "Ficha guardada");
   panel->box(FL_DOWN_BOX);
   panel->color(FL_WHITE);
   panel->align(FL_ALIGN_TOP_LEFT | FL_ALIGN_INSIDE);

   for (i = 0; i < 4; i++) {
      ficha[i] = new Fl_Box(430, 60 + 40 * i, 330, 30);
      ficha[i]->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
   }
   ficha[0]->label("(todavía no hay datos)");
}  /* Crear_ficha */


/*-------------------------------------------------------------------
 * Función:      Leer_formulario
 * Propósito:    Copiar el texto de los cuatro campos a una Persona.
 * Valor retorno: la persona leída
 * Notas:        atoi convierte el texto de la edad en un entero
 *               ("" se convierte en 0).
 */
Persona Leer_formulario(void) {
   Persona p;

   snprintf(p.nombre,    TAM_NOMBRE,    "%s", entrada_nombre->value());
   p.edad = atoi(entrada_edad->value());
   snprintf(p.telefono,  TAM_TELEFONO,  "%s", entrada_telefono->value());
   snprintf(p.direccion, TAM_DIRECCION, "%s", entrada_direccion->value());
   return p;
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
 * Propósito:    Mostrar los datos de la persona en el panel derecho.
 * Args entrada: p: copia de la persona
 */
void Mostrar_ficha(Persona p) {
   char linea[128];

   snprintf(linea, sizeof(linea), "Nombre:     %s", p.nombre);
   ficha[0]->copy_label(linea);
   snprintf(linea, sizeof(linea), "Edad:       %d años", p.edad);
   ficha[1]->copy_label(linea);
   snprintf(linea, sizeof(linea), "Teléfono:   %s", p.telefono);
   ficha[2]->copy_label(linea);
   snprintf(linea, sizeof(linea), "Dirección:  %s", p.direccion);
   ficha[3]->copy_label(linea);
   ficha[0]->window()->redraw();
}  /* Mostrar_ficha */


/*-------------------------------------------------------------------
 * Función:      Mostrar_mensaje
 * Propósito:    Escribir un mensaje de color bajo los botones.
 * Args entrada: texto: mensaje
 *               color: color del texto
 */
void Mostrar_mensaje(const char texto[], Fl_Color color) {
   caja_mensaje->copy_label(texto);
   caja_mensaje->labelcolor(color);
   caja_mensaje->redraw();
}  /* Mostrar_mensaje */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_guardar
 * Propósito:    Callback de "Guardar": valida y muestra la ficha.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_pulsar_guardar(Fl_Widget *w, void *datos) {
   Persona p = Leer_formulario();
   int resultado = Persona_validar(p);

   if (resultado == VALIDA) {
      Mostrar_ficha(p);
      Mostrar_mensaje(MENSAJES[resultado], FL_DARK_GREEN);
   } else {
      Mostrar_mensaje(MENSAJES[resultado], FL_RED);
   }
}  /* Al_pulsar_guardar */


/*-------------------------------------------------------------------
 * Función:      Al_pulsar_limpiar
 * Propósito:    Callback de "Limpiar": vacía el formulario.
 * Args entrada: w, datos: los envía FLTK (aquí no se usan)
 */
void Al_pulsar_limpiar(Fl_Widget *w, void *datos) {
   Escribir_formulario(Persona_vacia());
}  /* Al_pulsar_limpiar */
