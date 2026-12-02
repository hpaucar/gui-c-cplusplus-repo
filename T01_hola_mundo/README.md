# T01 - Hola Mundo con raylib y raygui

![Captura](captura.png)

## Objetivo

Abrir una ventana, escribir texto y usar los dos primeros widgets de
raygui: una **etiqueta** y un **botón**.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `hola_mundo.c` | Programa completo |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -std=c99 -I../lib -o hola_mundo hola_mundo.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./hola_mundo
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o hola_mundo.exe hola_mundo.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
.\hola_mundo.exe
```

En los dos sistemas también puede usar `make run`.

## Conceptos

### 1. El esqueleto de todo programa raylib

```c
InitWindow(800, 450, "Título");    /* 1. Abrir la ventana          */
SetTargetFPS(60);                   /*    60 cuadros por segundo    */

while (!WindowShouldClose()) {      /* 2. Ciclo principal           */
   /* Actualizar: leer teclado/ratón y cambiar variables */
   BeginDrawing();
      ClearBackground(RAYWHITE);
      /* Dibujar */
   EndDrawing();
}

CloseWindow();                      /* 3. Cerrar la ventana         */
```

El ciclo se repite unas 60 veces por segundo. Cada vuelta dibuja la
pantalla completa desde cero: esto se llama un **frame**.

### 2. raygui: un archivo y una línea mágica

```c
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
```

`raygui.h` contiene toda la biblioteca. La línea `#define` va en **un
solo** archivo `.c` del programa.

### 3. Widgets en "modo inmediato"

```c
if (GuiButton((Rectangle){ 325, 220, 150, 40 }, "Saludar"))
   mostrar_saludo = !mostrar_saludo;
```

`GuiButton` dibuja el botón **y** devuelve 1 en el frame en que se hace
clic. No hay objetos ni "eventos" escondidos: es una llamada a función
dentro de un `if`.

`(Rectangle){ x, y, ancho, alto }` crea un `struct Rectangle` en el
momento. `x` e `y` son la esquina superior izquierda.

## Ejercicios

1. Cambie el color y el tamaño de "¡Hola Mundo!".
2. Agregue un segundo botón "Salir" que termine el programa
   (pista: use una variable `bool salir` en la condición del `while`).
3. Muestre cuántas veces se pulsó el botón "Saludar".
