/* Archivo:   contador.c
 *
 * Propósito: Manejar eventos con botones de raygui y con el teclado.
 *            Un contador entero se modifica con los botones "+1", "-1"
 *            y "Reiniciar", o con las flechas ARRIBA/ABAJO. Antes de
 *            reiniciar se pide confirmación con un GuiMessageBox.
 *
 * Compilar:  Ubuntu Linux (terminal):
 *               gcc -Wall -std=c99 -I../lib -o contador contador.c \
 *                   -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
 *            Windows (PowerShell, raylib instalado en C:\raylib):
 *               gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o contador.exe `
 *                   contador.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
 *            En ambos sistemas también funciona: make
 * Uso:       Ubuntu:  ./contador
 *            Windows: .\contador.exe
 *
 * Entrada:   Clics en los botones; teclas ARRIBA, ABAJO y R.
 * Salida:    El valor del contador, su paridad y la posición del ratón.
 *
 * Notas:
 * 1.  Las funciones Incrementar, Decrementar y Reiniciar reciben un
 *     PUNTERO al contador (int *). Así pueden modificar la variable
 *     de main. Si recibieran un int, solo cambiarían una copia.
 * 2.  En la llamada se pasa la dirección de la variable: &contador.
 * 3.  El contador no baja de VALOR_MINIMO ni sube de VALOR_MAXIMO.
 */
#include <stdbool.h>
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#define ANCHO_VENTANA 800
#define ALTO_VENTANA  450
#define VALOR_MINIMO  0
#define VALOR_MAXIMO  100

/* Prototipos */
void Incrementar(int *contador_p, int maximo);
void Decrementar(int *contador_p, int minimo);
void Reiniciar(int *contador_p);
bool Es_par(int valor);

/*-------------------------------------------------------------------*/
int main(void) {
   int  contador = 0;
   bool confirmar_reinicio = false;   /* ¿Está abierto el MessageBox? */
   int  respuesta;
   Vector2 raton;

   InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "T02 - Botones y eventos");
   SetTargetFPS(60);
   GuiSetStyle(DEFAULT, TEXT_SIZE, 20);

   while (!WindowShouldClose()) {
      /* 1. Actualizar: eventos del teclado */
      if (IsKeyPressed(KEY_UP))   Incrementar(&contador, VALOR_MAXIMO);
      if (IsKeyPressed(KEY_DOWN)) Decrementar(&contador, VALOR_MINIMO);
      if (IsKeyPressed(KEY_R))    confirmar_reinicio = true;
      raton = GetMousePosition();

      /* 2. Dibujar */
      BeginDrawing();
         ClearBackground(RAYWHITE);
         DrawText("Contador con eventos", 220, 30, 36, DARKBLUE);

         /* Valor del contador, centrado */
         const char *texto = TextFormat("%d", contador);
         DrawText(texto, (ANCHO_VENTANA - MeasureText(texto, 80)) / 2, 100, 80,
                  Es_par(contador) ? DARKGREEN : MAROON);
         DrawText(Es_par(contador) ? "(par)" : "(impar)", 365, 190, 20, GRAY);

         /* Mientras el MessageBox está abierto, los botones se bloquean */
         if (confirmar_reinicio) GuiLock();

         if (GuiButton((Rectangle){ 180, 240, 120, 50 }, "-1"))
            Decrementar(&contador, VALOR_MINIMO);
         if (GuiButton((Rectangle){ 340, 240, 120, 50 }, "Reiniciar"))
            confirmar_reinicio = true;
         if (GuiButton((Rectangle){ 500, 240, 120, 50 }, "+1"))
            Incrementar(&contador, VALOR_MAXIMO);

         GuiUnlock();

         GuiLabel((Rectangle){ 180, 320, 500, 30 },
                  "Teclado: ARRIBA = +1, ABAJO = -1, R = reiniciar");
         GuiStatusBar((Rectangle){ 0, ALTO_VENTANA - 30, ANCHO_VENTANA, 30 },
                      TextFormat("Ratón: (%d, %d)", (int) raton.x, (int) raton.y));

         if (confirmar_reinicio) {
            respuesta = GuiMessageBox((Rectangle){ 250, 140, 300, 160 },
                                      "Confirmar", "¿Reiniciar el contador?",
                                      "Sí;No");
            if (respuesta == 1) Reiniciar(&contador);
            if (respuesta >= 0) confirmar_reinicio = false;  /* Sí, No o X */
         }
      EndDrawing();
   }

   CloseWindow();
   return 0;
}  /* main */


/*-------------------------------------------------------------------
 * Función:      Incrementar
 * Propósito:    Sumar 1 al contador sin pasar del máximo.
 * Args entrada: maximo: valor más alto permitido
 * Args ent/sal: contador_p: puntero al contador que se modifica
 */
void Incrementar(int *contador_p, int maximo) {
   if (*contador_p < maximo)
      (*contador_p)++;      /* Los paréntesis son necesarios */
}  /* Incrementar */


/*-------------------------------------------------------------------
 * Función:      Decrementar
 * Propósito:    Restar 1 al contador sin bajar del mínimo.
 * Args entrada: minimo: valor más bajo permitido
 * Args ent/sal: contador_p: puntero al contador que se modifica
 */
void Decrementar(int *contador_p, int minimo) {
   if (*contador_p > minimo)
      (*contador_p)--;
}  /* Decrementar */


/*-------------------------------------------------------------------
 * Función:      Reiniciar
 * Propósito:    Poner el contador en cero.
 * Args salida:  contador_p: puntero al contador
 */
void Reiniciar(int *contador_p) {
   *contador_p = 0;
}  /* Reiniciar */


/*-------------------------------------------------------------------
 * Función:      Es_par
 * Propósito:    Indicar si un número es par.
 * Args entrada: valor
 * Valor retorno: true si valor es par, false si es impar
 */
bool Es_par(int valor) {
   return valor % 2 == 0;
}  /* Es_par */
