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
 * 1.  El struct Persona agrupa los datos. La lógica (limpiar, validar)
 *     está en funciones que reciben un puntero a Persona; la interfaz
 *     solo llama a esas funciones.
 * 2.  "Persona *p" permite modificar la persona; "const Persona *p"
 *     indica que la función solo la lee.
 * 3.  Copiar un struct completo es una asignación: guardada = borrador;
 * 4.  Solo un campo puede estar en modo edición a la vez. La variable
 *     campo_activo guarda cuál es (o SIN_CAMPO si ninguno).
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

/* Campos del formulario */
enum { SIN_CAMPO = -1, CAMPO_NOMBRE, CAMPO_EDAD, CAMPO_TELEFONO, CAMPO_DIRECCION };

/* Prototipos: lógica */
void Persona_limpiar(Persona *p);
bool Persona_validar(const Persona *p, char mensaje[], int tam_mensaje);
bool Es_telefono(const char *texto);

/* Prototipos: interfaz */
void Dibujar_formulario(Persona *p, int *campo_activo_p);
void Dibujar_ficha(const Persona *p, bool hay_ficha);
void Alternar_campo(int *campo_activo_p, int campo);

/*-------------------------------------------------------------------*/
int main(void) {
   Persona borrador;            /* Datos que se están escribiendo */
   Persona guardada;            /* Última persona válida          */
   bool    hay_ficha = false;
   int     campo_activo = SIN_CAMPO;
   char    mensaje[TAM_MENSAJE] = "Complete los datos y pulse Guardar";
   bool    error = false;

   InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "T04 - Formulario de una persona");
   SetTargetFPS(60);
   GuiSetStyle(DEFAULT, TEXT_SIZE, 18);

   Persona_limpiar(&borrador);
   Persona_limpiar(&guardada);

   while (!WindowShouldClose()) {
      BeginDrawing();
         ClearBackground(RAYWHITE);
         Dibujar_formulario(&borrador, &campo_activo);

         if (GuiButton((Rectangle){ 30, 330, 150, 40 }, "Guardar")) {
            campo_activo = SIN_CAMPO;
            if (Persona_validar(&borrador, mensaje, TAM_MENSAJE)) {
               guardada  = borrador;          /* Copia del struct */
               hay_ficha = true;
               error     = false;
            } else {
               error = true;
            }
         }
         if (GuiButton((Rectangle){ 200, 330, 150, 40 }, "Limpiar")) {
            Persona_limpiar(&borrador);
            campo_activo = SIN_CAMPO;
         }

         Dibujar_ficha(&guardada, hay_ficha);
         DrawText(mensaje, 30, 395, 18, error ? RED : DARKGREEN);
      EndDrawing();
   }

   CloseWindow();
   return 0;
}  /* main */


/*===================================================================
 * LÓGICA: no usa raylib ni raygui
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Persona_limpiar
 * Propósito:    Dejar todos los campos de la persona vacíos.
 * Args salida:  p: puntero a la persona
 */
void Persona_limpiar(Persona *p) {
   p->nombre[0]    = '\0';
   p->edad         = 0;
   p->telefono[0]  = '\0';
   p->direccion[0] = '\0';
}  /* Persona_limpiar */


/*-------------------------------------------------------------------
 * Función:      Persona_validar
 * Propósito:    Revisar que los datos de la persona sean correctos.
 * Args entrada: p:           puntero a la persona (solo lectura)
 *               tam_mensaje: tamaño del arreglo mensaje
 * Args salida:  mensaje:     texto que explica el resultado
 * Valor retorno: true si los datos son válidos, false si no
 */
bool Persona_validar(const Persona *p, char mensaje[], int tam_mensaje) {
   const char *error = NULL;

   if (strlen(p->nombre) == 0)
      error = "Error: el nombre es obligatorio";
   else if (p->edad <= 0 || p->edad > EDAD_MAXIMA)
      error = "Error: la edad debe estar entre 1 y 120";
   else if (!Es_telefono(p->telefono))
      error = "Error: el teléfono solo admite dígitos (6 a 15)";
   else if (strlen(p->direccion) == 0)
      error = "Error: la dirección es obligatoria";

   if (error != NULL) {
      strncpy(mensaje, error, tam_mensaje - 1);
      mensaje[tam_mensaje - 1] = '\0';
      return false;
   }
   strncpy(mensaje, "Persona guardada correctamente", tam_mensaje - 1);
   mensaje[tam_mensaje - 1] = '\0';
   return true;
}  /* Persona_validar */


/*-------------------------------------------------------------------
 * Función:      Es_telefono
 * Propósito:    Verificar que un texto tenga solo dígitos y un largo
 *               entre 6 y 15 caracteres.
 * Args entrada: texto: cadena terminada en '\0'
 * Valor retorno: true si es un teléfono válido
 * Notas:        Se recorre la cadena con un puntero: c apunta a cada
 *               carácter hasta llegar al '\0'.
 */
bool Es_telefono(const char *texto) {
   const char *c;
   int largo = 0;

   for (c = texto; *c != '\0'; c++) {
      if (*c < '0' || *c > '9') return false;
      largo++;
   }
   return largo >= 6 && largo <= 15;
}  /* Es_telefono */


/*===================================================================
 * INTERFAZ: usa raylib y raygui
 *===================================================================*/

/*-------------------------------------------------------------------
 * Función:      Dibujar_formulario
 * Propósito:    Dibujar los cuatro campos y escribir en la persona lo
 *               que el usuario teclea.
 * Args ent/sal: p:              puntero a la persona en edición
 *               campo_activo_p: puntero al campo en modo edición
 */
void Dibujar_formulario(Persona *p, int *campo_activo_p) {
   GuiGroupBox((Rectangle){ 20, 20, 360, 295 }, "Datos de la persona");

   GuiLabel((Rectangle){ 40, 40, 300, 24 }, "Nombre:");
   if (GuiTextBox((Rectangle){ 40, 64, 320, 32 }, p->nombre, TAM_NOMBRE,
                  *campo_activo_p == CAMPO_NOMBRE))
      Alternar_campo(campo_activo_p, CAMPO_NOMBRE);

   GuiLabel((Rectangle){ 40, 104, 300, 24 }, "Edad:");
   if (GuiValueBox((Rectangle){ 40, 128, 100, 32 }, NULL, &p->edad, 0,
                   EDAD_MAXIMA, *campo_activo_p == CAMPO_EDAD))
      Alternar_campo(campo_activo_p, CAMPO_EDAD);

   GuiLabel((Rectangle){ 40, 168, 300, 24 }, "Teléfono:");
   if (GuiTextBox((Rectangle){ 40, 192, 320, 32 }, p->telefono, TAM_TELEFONO,
                  *campo_activo_p == CAMPO_TELEFONO))
      Alternar_campo(campo_activo_p, CAMPO_TELEFONO);

   GuiLabel((Rectangle){ 40, 232, 300, 24 }, "Dirección:");
   if (GuiTextBox((Rectangle){ 40, 256, 320, 32 }, p->direccion, TAM_DIRECCION,
                  *campo_activo_p == CAMPO_DIRECCION))
      Alternar_campo(campo_activo_p, CAMPO_DIRECCION);
}  /* Dibujar_formulario */


/*-------------------------------------------------------------------
 * Función:      Alternar_campo
 * Propósito:    Activar un campo, o desactivarlo si ya estaba activo.
 * Args entrada: campo: campo sobre el que se hizo clic
 * Args ent/sal: campo_activo_p: puntero al campo activo
 */
void Alternar_campo(int *campo_activo_p, int campo) {
   if (*campo_activo_p == campo)
      *campo_activo_p = SIN_CAMPO;
   else
      *campo_activo_p = campo;
}  /* Alternar_campo */


/*-------------------------------------------------------------------
 * Función:      Dibujar_ficha
 * Propósito:    Mostrar los datos de la persona guardada.
 * Args entrada: p:         puntero a la persona (solo lectura)
 *               hay_ficha: false si todavía no se guardó nadie
 */
void Dibujar_ficha(const Persona *p, bool hay_ficha) {
   GuiPanel((Rectangle){ 410, 20, 370, 295 }, "Ficha guardada");

   if (!hay_ficha) {
      GuiLabel((Rectangle){ 430, 70, 330, 24 }, "(todavía no hay datos)");
      return;
   }
   GuiLabel((Rectangle){ 430,  70, 330, 24 }, TextFormat("Nombre:    %s", p->nombre));
   GuiLabel((Rectangle){ 430, 110, 330, 24 }, TextFormat("Edad:      %d años", p->edad));
   GuiLabel((Rectangle){ 430, 150, 330, 24 }, TextFormat("Teléfono:  %s", p->telefono));
   GuiLabel((Rectangle){ 430, 190, 330, 24 }, TextFormat("Dirección: %s", p->direccion));
}  /* Dibujar_ficha */
