# T03 - Controles de entrada

![Captura](captura.png)

## Objetivo

Conocer los widgets de entrada de raygui y guardar todos sus valores en
un `struct`, que se pasa a las funciones con un **puntero**.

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

`main` declara una sola variable `Estado estado;` y pasa su dirección:
`Dibujar_controles(&estado);`.

### 2. El operador flecha

Con un puntero a struct, `e->radio` es lo mismo que `(*e).radio`.

### 3. `const` indica "solo lectura"

```c
void Dibujar_controles(Estado *e);            /* modifica el estado */
void Dibujar_vista_previa(const Estado *e);   /* solo lo lee        */
```

### 4. Los widgets escriben a través de punteros

```c
GuiSlider(..., &e->radio, 20, 120);
```

raygui recibe la dirección del campo y guarda ahí el nuevo valor.

### 5. Modo edición de un GuiTextBox

Un cuadro de texto acepta teclas solo cuando está en modo edición.
`GuiTextBox` devuelve 1 al hacer clic sobre él (o al pulsar ENTER), y
el programa alterna una variable `bool`:

```c
if (GuiTextBox(r, e->texto, TAM_TEXTO, e->editando_texto))
   e->editando_texto = !e->editando_texto;
```

## Ejercicios

1. Agregue la opción "Morado" al `GuiComboBox` (`PURPLE`).
2. Agregue un `GuiSlider` para rotar la figura (parámetro `rotation` de `DrawPoly`).
3. Agregue un campo `int veces` y dibuje el texto esa cantidad de veces.
