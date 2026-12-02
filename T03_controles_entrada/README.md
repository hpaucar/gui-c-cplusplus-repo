# T03 - Controles de entrada

![Captura](captura.png)

## Objetivo

Conocer los widgets de entrada de raygui y guardar todos sus valores en
un `struct`, que se pasa a las funciones **por valor** y se devuelve
con `return`.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `controles.c` | Panel de controles y vista previa de una figura |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -std=c99 -I../lib -o controles controles.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./controles
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o controles.exe controles.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
.\controles.exe
```

En los dos sistemas también puede usar `make run`.

## Widgets usados

| Widget | Tipo del valor | Uso en el programa |
|--------|----------------|--------------------|
| `GuiTextBox` | `char[]` | texto bajo la figura |
| `GuiSlider` | `float` | tamaño de la figura |
| `GuiSpinner` | `int` | número de lados (3 a 12) |
| `GuiComboBox` | `int` (opción) | color |
| `GuiCheckBox` | `bool` | figura rellena o solo borde |
| `GuiToggle` | `bool` | fondo claro u oscuro |
| `GuiGroupBox` | - | marco con título |

## Conceptos

### 1. Un struct para todo el estado

```c
typedef struct {
   char  texto[TAM_TEXTO];
   float radio;
   int   lados;
   ...
} Estado;
```

`main` declara una sola variable `Estado estado;`.

### 2. Un struct se pasa y se devuelve por valor

```c
Estado Dibujar_controles(Estado e);     /* recibe una copia, devuelve la copia cambiada */
void   Dibujar_vista_previa(Estado e);  /* solo lee la copia                            */

estado = Dibujar_controles(estado);     /* main guarda el estado nuevo */
Dibujar_vista_previa(estado);
```

Al pasar o devolver un struct se copian **todos** sus campos, incluso
el arreglo `texto`. Los campos se leen con el punto: `e.radio`.

### 3. Una regla de raygui: algunos widgets piden `&`

```c
GuiSlider(..., &e.radio, 20, 120);
```

`GuiSlider`, `GuiSpinner`, `GuiComboBox`, `GuiCheckBox` y `GuiToggle`
necesitan saber **dónde** guardar el nuevo valor, por eso reciben
`&campo`. Es una regla de la biblioteca raygui. **Nuestras funciones no
usan punteros**: los punteros se estudian en T05.

### 4. Modo edición de un GuiTextBox

Un cuadro de texto acepta teclas solo cuando está en modo edición.
`GuiTextBox` devuelve 1 al hacer clic sobre él (o al pulsar ENTER), y
el programa alterna una variable `bool`:

```c
if (GuiTextBox(r, e.texto, TAM_TEXTO, e.editando_texto))
   e.editando_texto = !e.editando_texto;
```

## Ejercicios

1. Agregue la opción "Morado" al `GuiComboBox` (`PURPLE`).
2. Agregue un `GuiSlider` para rotar la figura (parámetro `rotation` de `DrawPoly`).
3. Agregue un campo `int veces` y dibuje el texto esa cantidad de veces.
