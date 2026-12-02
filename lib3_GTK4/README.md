# GTK4 (C)

Tutoriales para aprender interfaces gráficas con [GTK4](https://www.gtk.org/),
la biblioteca del escritorio GNOME. Está escrita en **C** y sus
ventanas se ven modernas, con el estilo del sistema.

Son las **mismas cinco aplicaciones** de la carpeta
[raylib-raygui](../lib2_raylib-raygui/) y de [FLTK](../lib1_FLTK/), para que cada
estudiante elija la biblioteca que le resulte más cómoda.

## Ideas comunes a los cinco tutoriales

| Idea | Cómo se ve en el código |
|------|-------------------------|
| Esquema de un programa | `main` crea una `GtkApplication`; GTK llama a `Al_activar`, que crea la ventana |
| Ordenar widgets | cajas (`GtkBox`) y rejillas (`GtkGrid`), no coordenadas |
| Callback | se conecta con `g_signal_connect(boton, "clicked", G_CALLBACK(Al_pulsar), NULL)` |
| Estado del programa | variables **globales**, porque GTK llama a los callbacks |
| Paso de argumentos | nuestras funciones reciben **valores** y devuelven resultados |
| Punteros | solo en la lista enlazada de T05 (`Nodo *`, `Nodo **`) |

### Sobre `GtkWidget *`

GTK entrega cada widget como un **manejador** (`GtkWidget *boton`). Lo
usamos como el "nombre" del widget para darle órdenes:

```c
GtkWidget *boton = gtk_button_new_with_label("Saludar");
gtk_widget_set_visible(boton, true);
```

Es la forma de trabajar de GTK. Nuestras funciones de lógica no usan
punteros; los punteros propios se estudian en la lista enlazada de T05.

## Instalación

### Ubuntu Linux

```bash
sudo apt update
sudo apt install build-essential libgtk-4-dev
pkg-config --modversion gtk4
```

Se necesita GTK 4.12 o más nuevo (Ubuntu 24.04 o posterior).

### Windows (PowerShell + MSYS2)

1. Instale MSYS2 desde <https://www.msys2.org> en `C:\msys64`.
2. Abra la terminal **MSYS2 UCRT64** y ejecute:

   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gtk4 mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-make
   ```

3. En cada nueva ventana de PowerShell, agregue el compilador al `PATH`:

   ```powershell
   $env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
   pkg-config --modversion gtk4
   ```

## Compilar y ejecutar

Ejemplo con T01 (los demás son iguales, ver el `README.md` de cada carpeta):

**Ubuntu Linux**

```bash
cd lib3_GTK4/T01_hola_mundo
gcc -Wall -o hola_mundo hola_mundo.c $(pkg-config --cflags --libs gtk4)
./hola_mundo
```

**Windows (PowerShell)**

```powershell
cd lib3_GTK4\T01_hola_mundo
$gtk = (pkg-config --cflags --libs gtk4) -split ' '
gcc -Wall -o hola_mundo.exe hola_mundo.c $gtk
.\hola_mundo.exe
```

La primera línea guarda en `$gtk` las opciones de GTK separadas una por
una, para pasarlas a `gcc`.

**Con make:** `make run` en Ubuntu, `mingw32-make run` en Windows.

## Tutoriales

| Tutorial | Qué se aprende | Widgets de GTK4 |
|----------|----------------|-----------------|
| [T01_hola_mundo](T01_hola_mundo/) | Aplicación, ventana, primera señal | `GtkLabel`, `GtkButton`, `GtkBox` |
| [T02_botones_eventos](T02_botones_eventos/) | Botones, teclado, ratón, confirmación | `GtkButton`, `GtkEventControllerKey`, `GtkEventControllerMotion`, `GtkAlertDialog` |
| [T03_controles_entrada](T03_controles_entrada/) | Widgets de entrada y dibujo con cairo | `GtkEntry`, `GtkScale`, `GtkSpinButton`, `GtkDropDown`, `GtkCheckButton`, `GtkToggleButton`, `GtkDrawingArea` |
| [T04_formulario_persona](T04_formulario_persona/) | Formulario de una persona y validación | `GtkEntry`, `GtkSpinButton`, `GtkGrid`, `GtkFrame` |
| [T05_mini_agenda](T05_mini_agenda/) | Mini agenda con **lista enlazada simple** | `GtkListBox`, `GtkScrolledWindow` y los anteriores |
