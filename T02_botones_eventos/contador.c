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
 * 1.  Las funciones reciben los argumentos POR VALOR: trabajan con una
 *     copia del contador. Por eso Incrementar y Decrementar DEVUELVEN
 *     el nuevo valor, y main lo guarda con una asignación:
 *        contador = Incrementar(contador, VALOR_MAXIMO);
 * 2.  El contador no baja de VALOR_MINIMO ni sube de VALOR_MAXIMO.
 * 3.  GuiMessageBox devuelve -1 mientras nadie responde, 0 si se
 *     cierra con la X, y 1, 2, ... según el botón pulsado.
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
int  Incrementar(int contador, int maximo);
int  Decrementar(int contador, int minimo);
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
      if (IsKeyPressed(KEY_UP))   contador = Incrementar(contador, VALOR_MAXIMO);
      if (IsKeyPressed(KEY_DOWN)) contador = Decrementar(contador, VALOR_MINIMO);
      if (IsKeyPressed(KEY_R))    confirmar_reinicio = true;
      raton = GetMousePosition();

      /* 2. Dibujar */
      BeginDrawing();
         ClearBackground(RAYWHITE);
         DrawText("Contador con eventos", 220, 30, 36, DARKBLUE);

         /* Valor del contador, centrado */
         DrawText(TextFormat("%d", contador),
                  (ANCHO_VENTANA - MeasureText(TextFormat("%d", contador), 80)) / 2,
                  100, 80, Es_par(contador) ? DARKGREEN : MAROON);
         DrawText(Es_par(contador) ? "(par)" : "(impar)", 365, 190, 20, GRAY);

         /* Mientras el MessageBox está abierto, los botones se bloquean */
         if (confirmar_reinicio) GuiLock();

         if (GuiButton((Rectangle){ 180, 240, 120, 50 }, "-1"))
            contador = Decrementar(contador, VALOR_MINIMO);
         if (GuiButton((Rectangle){ 340, 240, 120, 50 }, "Reiniciar"))
            confirmar_reinicio = true;
         if (GuiButton((Rectangle){ 500, 240, 120, 50 }, "+1"))
            contador = Incrementar(contador, VALOR_MAXIMO);

         GuiUnlock();

         GuiLabel((Rectangle){ 180, 320, 500, 30 },
                  "Teclado: ARRIBA = +1, ABAJO = -1, R = reiniciar");
         GuiStatusBar((Rectangle){ 0, ALTO_VENTANA - 30, ANCHO_VENTANA, 30 },
                      TextFormat("Ratón: (%d, %d)", (int) raton.x, (int) raton.y));

         if (confirmar_reinicio) {
            respuesta = GuiMessageBox((Rectangle){ 250, 140, 300, 160 },
                                      "Confirmar", "¿Reiniciar el contador?",
                                      "Sí;No");
            if (respuesta == 1) contador = 0;
            if (respuesta >= 0) confirmar_reinicio = false;  /* Sí, No o X */
         }
      EndDrawing();
   }

   CloseWindow();
   return 0;
}  /* main */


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
   return contador;         /* main recibe el nuevo valor */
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
