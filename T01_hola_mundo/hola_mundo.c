/* Archivo:   hola_mundo.c
 *
 * Propósito: Primer programa con raylib y raygui. Abre una ventana,
 *            dibuja el clásico "Hola Mundo" con raylib y agrega dos
 *            widgets de raygui: una etiqueta (GuiLabel) y un botón
 *            (GuiButton) que muestra u oculta un saludo.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -std=c99 -I../lib -o hola_mundo hola_mundo.c \
 *                   -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
 *            Windows (PowerShell, raylib instalado en C:\raylib):
 *               gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o hola_mundo.exe `
 *                   hola_mundo.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./hola_mundo
 *            Windows: .\hola_mundo.exe
 *
 * Entrada:   Clic del ratón sobre el botón "Saludar".
 * Salida:    Una ventana de 800x450 con texto y un botón.
 *
 * Notas:
 * 1.  Todo programa raylib sigue el mismo esquema:
 *        InitWindow -> while (!WindowShouldClose()) { ... } -> CloseWindow
 * 2.  Dentro del ciclo, el dibujo siempre va entre BeginDrawing() y
 *     EndDrawing(). Cada vuelta del ciclo es un "frame" (cuadro).
 * 3.  raygui es una biblioteca de "modo inmediato": el widget se dibuja
 *     y se consulta en la MISMA llamada. GuiButton devuelve 1 en el
 *     frame en que se hizo clic.
 * 4.  RAYGUI_IMPLEMENTATION se define en UN SOLO archivo .c del
 *     programa, antes de incluir raygui.h.
 */
#include <stdbool.h>
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450

/* Prototipos */
void Dibujar_saludo(const char mensaje[], int x, int y);

/*-------------------------------------------------------------------*/
int main(void) {
   bool mostrar_saludo = false;   /* Estado del programa */

   InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "T01 - Hola Mundo con raylib y raygui");
   SetTargetFPS(60);              /* 60 frames por segundo */
   GuiSetStyle(DEFAULT, TEXT_SIZE, 20);

   while (!WindowShouldClose()) {      /* ESC o la X cierran la ventana */
      /* 1. Actualizar: aquí iría la lógica (en este ejemplo es mínima) */

      /* 2. Dibujar */
      BeginDrawing();
         ClearBackground(RAYWHITE);

         /* Texto con raylib puro */
         DrawText("¡Hola Mundo!", 280, 80, 40, DARKBLUE);

         /* Widgets de raygui */
         GuiLabel((Rectangle){ 220, 160, 400, 30 },
                  "Esta etiqueta es un GuiLabel de raygui");

         if (GuiButton((Rectangle){ 325, 220, 150, 40 }, "Saludar"))
            mostrar_saludo = !mostrar_saludo;   /* Alterna true/false */

         if (mostrar_saludo)
            Dibujar_saludo("Bienvenido a San Marcos - FISI", 230, 300);

         DrawFPS(10, 10);
      EndDrawing();
   }

   CloseWindow();
   return 0;
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Dibujar_saludo
 * Propósito:    Dibujar un mensaje dentro de un rectángulo de color.
 * Args entrada: mensaje: cadena (arreglo de char) a mostrar;
 *                        const indica que no se modifica
 *               x, y:    esquina superior izquierda del texto
 * Notas:        MeasureText devuelve el ancho en píxeles del texto,
 *               así el rectángulo se ajusta al largo del mensaje.
 */
void Dibujar_saludo(const char mensaje[], int x, int y) {
   int tam_fuente = 22;
   int ancho = MeasureText(mensaje, tam_fuente);

   DrawRectangle(x - 10, y - 10, ancho + 20, tam_fuente + 20, SKYBLUE);
   DrawText(mensaje, x, y, tam_fuente, DARKGRAY);
}  /* Dibujar_saludo */
