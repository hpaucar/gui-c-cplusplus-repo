# T04 - Formulario de una persona (GTK4)

![Captura](captura.png)

## Objetivo

Capturar los datos de **una** persona, validarlos y mostrarlos en una ficha. Es el paso previo a la mini agenda.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `formulario.c` | Formulario, validación y ficha |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -o formulario formulario.c $(pkg-config --cflags --libs gtk4)
./formulario
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
$gtk = (pkg-config --cflags --libs gtk4) -split ' '
gcc -Wall -o formulario.exe formulario.c $gtk
.\formulario.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. La misma lógica que en raylib

`Persona_vacia`, `Persona_validar` y `Es_telefono` son idénticas a las
de la versión raylib. Solo cambia la interfaz.

### 2. Leer y escribir el formulario por valor

```c
Persona Leer_formulario(void);          /* campos -> struct Persona */
void    Escribir_formulario(Persona p);  /* struct Persona -> campos */
void    Mostrar_ficha(Persona p);
```

### 3. GtkGrid: filas y columnas

```c
gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Nombre:"), 0, 0, 1, 1);  /* columna 0, fila 0 */
gtk_grid_attach(GTK_GRID(grid), entrada_nombre,           1, 0, 1, 1);  /* columna 1, fila 0 */
```

### 4. Mensajes de color con clases de estilo

```c
gtk_widget_add_css_class(etiqueta_mensaje, "error");     /* rojo  */
gtk_widget_add_css_class(etiqueta_mensaje, "success");   /* verde */
```

## Ejercicios

1. Agregue el campo `correo` y valide que contenga `@` (recorra la cadena con un índice).
2. No permita nombres de menos de 3 letras (nuevo código de error y su mensaje).
3. Agregue un `GtkCheckButton` "Es estudiante" (campo `bool` en `Persona`).
