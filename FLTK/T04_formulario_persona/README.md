# T04 - Formulario de una persona (FLTK)

![Captura](captura.png)

## Objetivo

Capturar los datos de **una** persona, validarlos y mostrarlos en una ficha. Es el paso previo a la mini agenda.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `formulario.cxx` | Formulario, validación y ficha |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
g++ -Wall -o formulario formulario.cxx $(fltk-config --cxxflags --ldflags)
./formulario
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
g++ -Wall -o formulario.exe formulario.cxx -mwindows -lfltk -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
.\formulario.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. La misma lógica que en C

`Persona_vacia`, `Persona_validar` y `Es_telefono` son idénticas a las
de la versión raylib. Solo cambia la interfaz.

### 2. Leer y escribir el formulario por valor

```cpp
Persona Leer_formulario(void);        /* campos -> struct Persona */
void    Escribir_formulario(Persona p); /* struct Persona -> campos */
void    Mostrar_ficha(Persona p);
```

El callback de "Guardar" solo une las piezas:

```cpp
Persona p = Leer_formulario();
int resultado = Persona_validar(p);
if (resultado == VALIDA) Mostrar_ficha(p);
```

### 3. Widgets de texto

- `Fl_Input`: cualquier texto. `value()` lo lee, `value("...")` lo cambia.
- `Fl_Int_Input`: solo dígitos. `atoi(value())` lo convierte en entero.
- `maximum_size(n)` limita la cantidad de caracteres.

## Ejercicios

1. Agregue el campo `correo` y valide que contenga `@` (recorra la cadena con un índice).
2. No permita nombres de menos de 3 letras (nuevo código de error y su mensaje).
3. Agregue un `Fl_Check_Button` "Es estudiante" (campo `bool` en `Persona`).
