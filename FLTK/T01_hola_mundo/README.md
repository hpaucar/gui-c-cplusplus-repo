# T01 - Hola Mundo con FLTK

![Captura](captura.png)

## Objetivo

Abrir una ventana, mostrar texto y responder al clic de un **botón** con un *callback*.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `hola_mundo.cxx` | Programa completo |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
g++ -Wall -o hola_mundo hola_mundo.cxx $(fltk-config --cxxflags --ldflags)
./hola_mundo
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
g++ -Wall -o hola_mundo.exe hola_mundo.cxx -mwindows -lfltk -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
.\hola_mundo.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. El esqueleto de todo programa FLTK

```cpp
Fl_Window *ventana = new Fl_Window(800, 450, "Título");  /* 1. Crear la ventana   */
/* ... crear los widgets ... */                           /* 2. Crear los widgets  */
ventana->end();                                           /* 3. Cerrar la ventana  */
ventana->show(argc, argv);                                /* 4. Mostrarla          */
return Fl::run();                                         /* 5. Esperar eventos    */
```

Todo widget que se crea entre `new Fl_Window` y `end()` queda dentro de
la ventana. `Fl::run()` se queda esperando clics y teclas hasta que se
cierra la ventana.

### 2. Callbacks: FLTK llama a nuestra función

```cpp
boton->callback(Al_pulsar_saludar);

void Al_pulsar_saludar(Fl_Widget *w, void *datos) {
   mostrar_saludo = !mostrar_saludo;
   Mostrar_saludo(mostrar_saludo);
}
```

No llamamos a `Al_pulsar_saludar` nosotros: FLTK la llama cuando se hace
clic. Por eso su encabezado lo fija FLTK.

### 3. Estado en variables globales

`mostrar_saludo` es global porque el callback la necesita y FLTK no nos
deja pasarle nuestros propios argumentos de forma simple.

### Diferencia con raylib

En raylib el programa dibuja **todo** 60 veces por segundo. En FLTK el
programa **espera** eventos y solo actúa cuando ocurre uno.

## Ejercicios

1. Cambie el color y el tamaño de "¡Hola Mundo!" (`labelcolor`, `labelsize`).
2. Agregue un botón "Salir" cuyo callback llame a `exit(0)`.
3. Muestre en una etiqueta cuántas veces se pulsó "Saludar" (use `copy_label`).
