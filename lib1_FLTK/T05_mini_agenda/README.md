# T05 - Mini agenda con lista enlazada simple (FLTK)

![Captura](captura.png)

## Objetivo

Mini agenda que guarda personas (nombre, edad, teléfono y dirección) en una **lista enlazada simple**. Permite agregar, buscar, ver, editar y eliminar.

Es el **único** tutorial con punteros propios, y solo en las funciones de la lista (`Lista_...`).

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `agenda.h` | Tipos `Persona` y `Nodo`, prototipos |
| `agenda.cpp` | Lógica: la lista enlazada (no usa FLTK) |
| `main.cpp` | Interfaz gráfica |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
g++ -Wall -o mini_agenda main.cpp agenda.cpp $(fltk-config --cxxflags --ldflags)
./mini_agenda
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
g++ -Wall -o mini_agenda.exe main.cpp agenda.cpp -mwindows -lfltk -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
.\mini_agenda.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. La lógica es la misma de la versión raylib

`agenda.cpp` es el mismo código C de `lib2_raylib-raygui/T05_mini_agenda/agenda.c`.
Solo cambia una línea, porque en C++ el resultado de `malloc` se convierte:

```cpp
Nodo *nuevo = (Nodo *) malloc(sizeof(Nodo));
```

Vea el `README.md` de la versión raylib para la explicación completa de
la lista enlazada (dibujos, `Nodo **`, eliminar un nodo).

### 2. La lista en pantalla: Fl_Hold_Browser

```cpp
navegador->clear();
for (i = 0; i < cantidad; i++)
   navegador->add(Lista_obtener(lista, i).nombre);
```

`Fl_Hold_Browser` numera sus líneas **desde 1**; la lista enlazada desde
0. Por eso: `seleccion = navegador->value() - 1;`

### 3. Un callback por botón

Cada botón tiene su callback (`Al_agregar`, `Al_editar`, ...). Cada uno
lee el formulario, llama a una función `Lista_...` y actualiza la
pantalla.

### 4. Liberar la memoria

Cuando se cierra la ventana, `Fl::run()` termina y `main` llama a
`Lista_liberar(&lista)`.

## Ejercicios

1. Escriba `bool Lista_insertar_inicio(Nodo **cabeza_p, Persona p)`.
2. Inserte en orden alfabético por nombre (pista: `strcmp`).
3. Haga que la búsqueda no distinga mayúsculas de minúsculas.
4. Guarde la agenda en un archivo de texto al salir y léala al iniciar.
