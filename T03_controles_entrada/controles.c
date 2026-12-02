/* Archivo:   controles.c
 *
 * Propósito: Conocer los widgets de entrada de raygui. El panel de la
 *            izquierda tiene controles (GuiTextBox, GuiSlider,
 *            GuiSpinner, GuiComboBox, GuiCheckBox, GuiToggle) y el
 *            panel de la derecha dibuja una figura que cambia según
 *            los valores elegidos.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -std=c99 -I../lib -o controles controles.c \
 *                   -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
 *            Windows (PowerShell, raylib instalado en C:\raylib):
 *               gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o controles.exe `
 *                   controles.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./controles
 *            Windows: .\controles.exe
 *
 * Entrada:   Texto, tamaño, número de lados, color, relleno y fondo.
 * Salida:    Una vista previa de la figura con el texto escrito.
 *
 * Notas:
 * 1.  Todo el estado de la pantalla se guarda en un struct Estado.
 * 2.  Las funciones reciben el struct POR VALOR (una copia).
 *     Dibujar_controles cambia su copia y la DEVUELVE; main la guarda:
 *        estado = Dibujar_controles(estado);
 *     Dibujar_vista_previa solo lee el estado y no devuelve nada.
 * 3.  Al asignar o devolver un struct se copian TODOS sus campos,
 *     incluso el arreglo texto.
 * 4.  Algunos widgets de raygui (GuiSlider, GuiSpinner, GuiComboBox,
 *     GuiCheckBox, GuiToggle) piden la dirección de la variable que
 *     cambian: &e.radio. Es una regla de la biblioteca raygui; nuestras
 *     funciones no usan punteros.
 * 5.  Un GuiTextBox solo acepta teclas cuando está en "modo edición".
 *     Al hacer clic sobre él (o pulsar ENTER) devuelve 1 y se alterna
 *     ese modo.
 */
#include <stdbool.h>
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450
#define TAM_TEXTO     32

typedef struct {
   char  texto[TAM_TEXTO];   /* Texto que se muestra bajo la figura */
   bool  editando_texto;     /* ¿El GuiTextBox está en modo edición? */
   float radio;              /* Tamaño de la figura (GuiSlider)      */
   int   lados;              /* Número de lados (GuiSpinner)         */
   bool  editando_lados;     /* ¿El GuiSpinner está en modo edición? */
   int   indice_color;       /* Opción del GuiComboBox               */
   bool  relleno;            /* GuiCheckBox                          */
   bool  modo_oscuro;        /* GuiToggle: fondo oscuro o claro      */
} Estado;

/* Prototipos */
Estado Estado_inicial(void);
Estado Dibujar_controles(Estado e);
void   Dibujar_vista_previa(Estado e);
Color  Color_elegido(int indice);

/*-------------------------------------------------------------------*/
int main(void) {
   Estado estado;

   InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "T03 - Controles de entrada");
   SetTargetFPS(60);
   GuiSetStyle(DEFAULT, TEXT_SIZE, 18);

   estado = Estado_inicial();

   while (!WindowShouldClose()) {
      BeginDrawing();
         ClearBackground(RAYWHITE);
         estado = Dibujar_controles(estado);   /* Recibe el estado nuevo */
         Dibujar_vista_previa(estado);
      EndDrawing();
   }

   CloseWindow();
   return 0;
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Estado_inicial
 * Propósito:    Crear un estado con los valores iniciales.
 * Valor retorno: el estado inicial
 */
Estado Estado_inicial(void) {
   Estado e;

   TextCopy(e.texto, "raygui");
   e.editando_texto = false;
   e.radio          = 80.0f;
   e.lados          = 6;
   e.editando_lados = false;
   e.indice_color   = 0;
   e.relleno        = true;
   e.modo_oscuro    = false;
   return e;
}  /* Estado_inicial */


/*-------------------------------------------------------------------
 * Función:      Dibujar_controles
 * Propósito:    Dibujar el panel de controles y guardar en el estado
 *               los valores que el usuario cambia.
 * Args entrada: e: copia del estado actual
 * Valor retorno: el estado con los cambios del usuario
 */
Estado Dibujar_controles(Estado e) {
   GuiGroupBox((Rectangle){ 20, 20, 320, 410 }, "Controles");

   GuiLabel((Rectangle){ 40, 40, 280, 24 }, "Texto (GuiTextBox):");
   if (GuiTextBox((Rectangle){ 40, 66, 280, 34 }, e.texto, TAM_TEXTO,
                  e.editando_texto))
      e.editando_texto = !e.editando_texto;

   GuiLabel((Rectangle){ 40, 110, 280, 24 },
            TextFormat("Tamaño (GuiSlider): %.0f", e.radio));
   GuiSlider((Rectangle){ 60, 136, 220, 24 }, "20", "120", &e.radio, 20, 120);

   GuiLabel((Rectangle){ 40, 170, 280, 24 }, "Lados (GuiSpinner):");
   if (GuiSpinner((Rectangle){ 40, 196, 280, 34 }, NULL, &e.lados, 3, 12,
                  e.editando_lados))
      e.editando_lados = !e.editando_lados;

   GuiLabel((Rectangle){ 40, 240, 280, 24 }, "Color (GuiComboBox):");
   GuiComboBox((Rectangle){ 40, 266, 280, 34 }, "Azul;Rojo;Verde;Naranja",
               &e.indice_color);

   GuiCheckBox((Rectangle){ 40, 320, 24, 24 }, "Relleno (GuiCheckBox)",
               &e.relleno);

   GuiToggle((Rectangle){ 40, 370, 280, 40 },
             e.modo_oscuro ? "Fondo oscuro (GuiToggle)" : "Fondo claro (GuiToggle)",
             &e.modo_oscuro);

   return e;   /* Devuelve la copia modificada */
}  /* Dibujar_controles */


/*-------------------------------------------------------------------
 * Función:      Dibujar_vista_previa
 * Propósito:    Dibujar la figura y el texto según el estado actual.
 * Args entrada: e: copia del estado (solo se lee)
 */
void Dibujar_vista_previa(Estado e) {
   Rectangle panel  = { 360, 20, 420, 410 };
   Vector2   centro = { panel.x + panel.width / 2, panel.y + 190 };
   Color     color  = Color_elegido(e.indice_color);
   Color     fondo  = e.modo_oscuro ? DARKGRAY : LIGHTGRAY;
   Color     letra  = e.modo_oscuro ? RAYWHITE : BLACK;
   int       ancho;

   DrawRectangleRec(panel, fondo);
   DrawText("Vista previa", (int) panel.x + 10, (int) panel.y + 10, 20, letra);

   if (e.relleno)
      DrawPoly(centro, e.lados, e.radio, 0.0f, color);
   else
      DrawPolyLinesEx(centro, e.lados, e.radio, 0.0f, 4.0f, color);

   ancho = MeasureText(e.texto, 24);
   DrawText(e.texto, (int) centro.x - ancho / 2, (int) panel.y + 340, 24, letra);
}  /* Dibujar_vista_previa */


/*-------------------------------------------------------------------
 * Función:      Color_elegido
 * Propósito:    Traducir la opción del GuiComboBox a un Color.
 * Args entrada: indice: 0 = azul, 1 = rojo, 2 = verde, 3 = naranja
 * Valor retorno: el Color de raylib correspondiente
 */
Color Color_elegido(int indice) {
   switch (indice) {
      case 1:  return RED;
      case 2:  return DARKGREEN;
      case 3:  return ORANGE;
      default: return BLUE;
   }
}  /* Color_elegido */
