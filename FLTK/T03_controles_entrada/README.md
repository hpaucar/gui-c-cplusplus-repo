# T03 - Controles de entrada (FLTK)

![Captura](captura.png)

## Objetivo

Conocer los widgets de entrada de FLTK, guardar sus valores en un `struct` y dibujar una figura **sin crear clases**.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `controles.cpp` | Panel de controles y vista previa de una figura |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
g++ -Wall -o controles controles.cpp $(fltk-config --cxxflags --ldflags)
./controles
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
g++ -Wall -o controles.exe controles.cpp -mwindows -lfltk -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
.\controles.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. Widgets usados

| Widget | Valor | Uso en el programa |
|--------|-------|--------------------|
| `Fl_Input` | texto | texto bajo la figura |
| `Fl_Hor_Value_Slider` | número | tamaño de la figura |
| `Fl_Spinner` | número | número de lados (3 a 12) |
| `Fl_Choice` | opción | color |
| `Fl_Check_Button` | 0 / 1 | figura rellena o solo borde |
| `Fl_Toggle_Button` | 0 / 1 | fondo claro u oscuro |

Cada widget se lee con `value()`.

### 2. Un struct que entra y sale por valor

```cpp
Estado Leer_controles(void);          /* devuelve un struct con los valores */
void   Mostrar_vista_previa(Estado e); /* recibe una copia                   */

estado = Leer_controles();
Mostrar_vista_previa(estado);
```

### 3. Dibujar sin clases: un "tipo de caja" propio

Para dibujar en FLTK normalmente se crea una clase. Aquí se usa otra
forma: registrar **una función** como tipo de caja.

```cpp
Fl::set_boxtype(CAJA_FIGURA, Dibujar_figura, 0, 0, 0, 0);
vista->box(CAJA_FIGURA);      /* FLTK llamará a Dibujar_figura */
```

Dentro de `Dibujar_figura` se pinta con `fl_color`, `fl_rectf`,
`fl_begin_polygon`, `fl_vertex` y `fl_end_polygon`.

## Ejercicios

1. Agregue la opción "Morado" al `Fl_Choice` (`fl_rgb_color(128, 0, 128)`).
2. Agregue un deslizador para rotar la figura (sume el ángulo en `fl_vertex`).
3. Dibuje el texto dos veces más pequeño si tiene más de 15 letras.
