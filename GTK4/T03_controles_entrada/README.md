# T03 - Controles de entrada (GTK4)

![Captura](captura.png)

## Objetivo

Conocer los widgets de entrada de GTK4, guardar sus valores en un `struct` y dibujar una figura con **cairo**.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `controles.c` | Panel de controles y vista previa de una figura |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -o controles controles.c $(pkg-config --cflags --libs gtk4) -lm
./controles
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
$gtk = (pkg-config --cflags --libs gtk4) -split ' '
gcc -Wall -o controles.exe controles.c $gtk
.\controles.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. Widgets usados

| Widget | Se lee con | Uso en el programa |
|--------|-----------|--------------------|
| `GtkEntry` | `gtk_editable_get_text` | texto bajo la figura |
| `GtkScale` | `gtk_range_get_value` | tamaño de la figura |
| `GtkSpinButton` | `gtk_spin_button_get_value_as_int` | número de lados |
| `GtkDropDown` | `gtk_drop_down_get_selected` | color |
| `GtkCheckButton` | `gtk_check_button_get_active` | relleno |
| `GtkToggleButton` | `gtk_toggle_button_get_active` | fondo claro u oscuro |

### 2. Un struct que entra y sale por valor

```c
Estado Leer_controles(void);           /* devuelve un struct con los valores */
void   Mostrar_vista_previa(Estado e);  /* recibe una copia                   */
Color  Color_elegido(int indice);       /* devuelve un struct Color           */
```

### 3. Dibujar con GtkDrawingArea y cairo

```c
gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(vista), Dibujar_figura, NULL, NULL);
gtk_widget_queue_draw(vista);   /* pide volver a dibujar */
```

GTK llama a `Dibujar_figura` y le entrega un "pincel" de cairo (`cr`).
Con él se pinta: `cairo_set_source_rgb`, `cairo_line_to`, `cairo_fill`,
`cairo_show_text`.

### 4. Una señal con otro encabezado

`GtkDropDown` avisa con `"notify::selected"`, cuyo callback recibe tres
argumentos. Por eso tiene su propia función, `Al_cambiar_color`.

## Ejercicios

1. Agregue la opción "Morado" al `GtkDropDown` y a `Color_elegido`.
2. Agregue un `GtkScale` para rotar la figura (sume el ángulo en el `for`).
3. Dibuje un borde negro alrededor de la figura rellena (`cairo_fill_preserve` + `cairo_stroke`).
