/* Archivo:   formulario.c
 *
 * Propósito: Formulario para capturar los datos de UNA persona
 *            (nombre, edad, teléfono y dirección) con widgets de
 *            raygui. Al pulsar "Guardar" se validan los datos y, si
 *            son correctos, se copian a una ficha que se muestra a la
 *            derecha. Es el paso previo a la mini agenda (T05).
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -std=c99 -I../lib -o formulario formulario.c \
 *                   -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
 *            Windows (PowerShell, raylib instalado en C:\raylib):
 *               gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o formulario.exe `
 *                   formulario.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./formulario
 *            Windows: .\formulario.exe
 *
 * Entrada:   Los cuatro campos del formulario.
 * Salida:    La ficha de la persona guardada o un mensaje de error.
 *
 * Notas:
 * 1.  El struct Persona agrupa los datos. El struct Formulario agrupa
 *     la persona que se escribe y el campo que está en modo edición.
 * 2.  Todas las funciones reciben los argumentos POR VALOR. Si una
 *     función cambia algo, DEVUELVE el resultado:
 *        form = Dibujar_formulario(form);
 * 3.  Persona_validar devuelve un código (VALIDA o un tipo de error).
 *     El texto de cada código está en el arreglo MENSAJES.
 * 4.  Copiar un struct completo es una asignación: guardada = form.p;
 * 5.  GuiValueBox pide la dirección del entero que cambia (&f.p.edad).
 *     Es una regla de raygui; nuestras funciones no usan punteros.
 */
#include <stdbool.h>
#include <string.h>
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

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

typedef struct {
   Persona p;              /* Datos que se están escribiendo */
   int     campo_activo;   /* Campo en modo edición          */
} Formulario;

/* Campos del formulario */
enum { SIN_CAMPO = -1, CAMPO_NOMBRE, CAMPO_EDAD, CAMPO_TELEFONO, CAMPO_DIRECCION };

/* Resultados de la validación (posiciones del arreglo MENSAJES) */
enum { VALIDA, ERROR_NOMBRE, ERROR_EDAD, ERROR_TELEFONO, ERROR_DIRECCION };

const char MENSAJES[][TAM_MENSAJE] = {
   "Persona guardada correctamente",
   "Error: el nombre es obligatorio",
   "Error: la edad debe estar entre 1 y 120",
   "Error: el teléfono solo admite dígitos (6 a 15)",
   "Error: la dirección es obligatoria"
};

/* Prototipos: lógica */
Persona Persona_vacia(void);
int     Persona_validar(Persona p);
bool    Es_telefono(const char texto[]);

/* Prototipos: interfaz */
Formulario Dibujar_formulario(Formulario f);
void       Dibujar_ficha(Persona p, bool hay_ficha);
int        Alternar_campo(int campo_activo, int campo);

/*-------------------------------------------------------------------*/
int main(void) {
   Formulario form;
   Persona    guardada;              /* Última persona válida       */
   bool       hay_ficha = false;
   int        resultado = -1;        /* -1: todavía no se validó    */

   InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "T04 - Formulario de una persona");
   SetTargetFPS(60);
   GuiSetStyle(DEFAULT, TEXT_SIZE, 18);

   form.p            = Persona_vacia();
   form.campo_activo = SIN_CAMPO;
   guardada          = Persona_vacia();

   while (!WindowShouldClose()) {
      BeginDrawing();
         ClearBackground(RAYWHITE);
         form = Dibujar_formulario(form);

         if (GuiButton((Rectangle){ 30, 330, 150, 40 }, "Guardar")) {
            form.campo_activo = SIN_CAMPO;
            resultado = Persona_validar(form.p);
            if (resultado == VALIDA) {
               guardada  = form.p;          /* Copia del struct */
               hay_ficha = true;
            }
         }
         if (GuiButton((Rectangle){ 200, 330, 150, 40 }, "Limpiar")) {
            form.p            = Persona_vacia();
            form.campo_activo = SIN_CAMPO;
         }

         Dibujar_ficha(guardada, hay_ficha);

         if (resultado == -1)
            DrawText("Complete los datos y pulse Guardar", 30, 395, 18, DARKGRAY);
         else
            DrawText(MENSAJES[resultado], 30, 395, 18,
                     resultado == VALIDA ? DARKGREEN : RED);
      EndDrawing();
   }

   CloseWindow();
   return 0;
}  /* main */


/*===================================================================
 * LÓGICA: no usa raylib ni raygui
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
 * Notas:        Se recorre la cadena con un índice i hasta encontrar
 *               el carácter '\0'.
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
 * INTERFAZ: usa raylib y raygui
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Dibujar_formulario
 * Propósito:    Dibujar los cuatro campos y guardar lo que el usuario
 *               escribe.
 * Args entrada: f: copia del formulario actual
 * Valor retorno: el formulario con los cambios del usuario
 */
Formulario Dibujar_formulario(Formulario f) {
   GuiGroupBox((Rectangle){ 20, 20, 360, 295 }, "Datos de la persona");

   GuiLabel((Rectangle){ 40, 40, 300, 24 }, "Nombre:");
   if (GuiTextBox((Rectangle){ 40, 64, 320, 32 }, f.p.nombre, TAM_NOMBRE,
                  f.campo_activo == CAMPO_NOMBRE))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_NOMBRE);

   GuiLabel((Rectangle){ 40, 104, 300, 24 }, "Edad:");
   if (GuiValueBox((Rectangle){ 40, 128, 100, 32 }, NULL, &f.p.edad, 0,
                   EDAD_MAXIMA, f.campo_activo == CAMPO_EDAD))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_EDAD);

   GuiLabel((Rectangle){ 40, 168, 300, 24 }, "Teléfono:");
   if (GuiTextBox((Rectangle){ 40, 192, 320, 32 }, f.p.telefono, TAM_TELEFONO,
                  f.campo_activo == CAMPO_TELEFONO))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_TELEFONO);

   GuiLabel((Rectangle){ 40, 232, 300, 24 }, "Dirección:");
   if (GuiTextBox((Rectangle){ 40, 256, 320, 32 }, f.p.direccion, TAM_DIRECCION,
                  f.campo_activo == CAMPO_DIRECCION))
      f.campo_activo = Alternar_campo(f.campo_activo, CAMPO_DIRECCION);

   return f;
}  /* Dibujar_formulario */


/*-------------------------------------------------------------------
 * Función:      Alternar_campo
 * Propósito:    Activar un campo, o desactivarlo si ya estaba activo.
 * Args entrada: campo_activo: campo activo actual
 *               campo:        campo sobre el que se hizo clic
 * Valor retorno: el nuevo campo activo
 */
int Alternar_campo(int campo_activo, int campo) {
   if (campo_activo == campo)
      return SIN_CAMPO;
   return campo;
}  /* Alternar_campo */


/*-------------------------------------------------------------------
 * Función:      Dibujar_ficha
 * Propósito:    Mostrar los datos de la persona guardada.
 * Args entrada: p:         copia de la persona
 *               hay_ficha: false si todavía no se guardó nadie
 */
void Dibujar_ficha(Persona p, bool hay_ficha) {
   GuiPanel((Rectangle){ 410, 20, 370, 295 }, "Ficha guardada");

   if (!hay_ficha) {
      GuiLabel((Rectangle){ 430, 70, 330, 24 }, "(todavía no hay datos)");
      return;
   }
   GuiLabel((Rectangle){ 430,  70, 330, 24 }, TextFormat("Nombre:    %s", p.nombre));
   GuiLabel((Rectangle){ 430, 110, 330, 24 }, TextFormat("Edad:      %d años", p.edad));
   GuiLabel((Rectangle){ 430, 150, 330, 24 }, TextFormat("Teléfono:  %s", p.telefono));
   GuiLabel((Rectangle){ 430, 190, 330, 24 }, TextFormat("Dirección: %s", p.direccion));
}  /* Dibujar_ficha */
