# FLTK (C++ en estilo estructurado)

Tutoriales para aprender interfaces gráficas con
[FLTK](https://www.fltk.org/) (*Fast Light Toolkit*): una biblioteca
pequeña y rápida, con widgets clásicos (botones, cuadros de texto,
listas) que se ven iguales en Linux y Windows.

Son las **mismas cinco aplicaciones** de la carpeta
[raylib-raygui](../lib2_raylib-raygui/) y de [GTK4](../lib3_GTK4/), para que cada
estudiante elija la biblioteca que le resulte más cómoda.

## FLTK es C++, pero aquí lo usamos de forma estructurada

FLTK solo existe para C++. Los programas usan archivos `.cpp` y se
compilan con `g++`, pero están escritos como en C:

- **No se crean clases.** Solo funciones, variables, arreglos y `struct`.
- La **lógica** (validar una persona, la lista enlazada) es el mismo
  código C de los otros tutoriales.
- Lo único "de C++" es usar los widgets de FLTK:

  ```cpp
  Fl_Button *boton = new Fl_Button(325, 200, 150, 40, "Saludar");  /* crear */
  boton->callback(Al_pulsar_saludar);                               /* dar una orden */
  ```

  `new` crea el widget y devuelve su **manejador**; con `->` se le dan
  órdenes. Es la forma de trabajar de FLTK, como una llamada a función.

## Ideas comunes a los cinco tutoriales

| Idea | Cómo se ve en el código |
|------|-------------------------|
| Esquema de un programa | crear ventana → crear widgets → `end()` → `show()` → `Fl::run()` |
| Callback | `void Al_pulsar_algo(Fl_Widget *w, void *datos)`: FLTK la llama cuando ocurre el evento |
| Estado del programa | variables **globales**, porque FLTK llama a los callbacks |
| Paso de argumentos | nuestras funciones reciben **valores** y devuelven resultados |
| Punteros | solo en la lista enlazada de T05 (`Nodo *`, `Nodo **`) |

## Instalación

### Ubuntu Linux

```bash
sudo apt update
sudo apt install build-essential libfltk1.4-dev
fltk-config --version
```

En Ubuntu 24.04 o anterior use `libfltk1.3-dev`: los tutoriales
funcionan con FLTK 1.3 y 1.4.

### Windows (PowerShell + MSYS2)

1. Instale MSYS2 desde <https://www.msys2.org> en `C:\msys64`.
2. Abra la terminal **MSYS2 UCRT64** y ejecute:

   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-fltk mingw-w64-ucrt-x86_64-make
   ```

3. En cada nueva ventana de PowerShell, agregue el compilador al `PATH`:

   ```powershell
   $env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
   g++ --version
   ```

## Compilar y ejecutar

Ejemplo con T01 (los demás son iguales, ver el `README.md` de cada carpeta):

**Ubuntu Linux**

```bash
cd lib1_FLTK/T01_hola_mundo
g++ -Wall -o hola_mundo hola_mundo.cpp $(fltk-config --cxxflags --ldflags)
./hola_mundo
```

**Windows (PowerShell)**

```powershell
cd lib1_FLTK\T01_hola_mundo
g++ -Wall -o hola_mundo.exe hola_mundo.cpp -mwindows -lfltk -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
.\hola_mundo.exe
```

**Con make:** `make run` en Ubuntu, `mingw32-make run` en Windows.

## Tutoriales

| Tutorial | Qué se aprende | Widgets de FLTK |
|----------|----------------|-----------------|
| [T01_hola_mundo](T01_hola_mundo/) | Ventana, ciclo de eventos, primer callback | `Fl_Window`, `Fl_Box`, `Fl_Button` |
| [T02_botones_eventos](T02_botones_eventos/) | Botones, atajos de teclado, confirmación | `Fl_Button`, `fl_choice` |
| [T03_controles_entrada](T03_controles_entrada/) | Widgets de entrada y dibujo propio | `Fl_Input`, `Fl_Hor_Value_Slider`, `Fl_Spinner`, `Fl_Choice`, `Fl_Check_Button`, `Fl_Toggle_Button` |
| [T04_formulario_persona](T04_formulario_persona/) | Formulario de una persona y validación | `Fl_Input`, `Fl_Int_Input` |
| [T05_mini_agenda](T05_mini_agenda/) | Mini agenda con **lista enlazada simple** | `Fl_Hold_Browser` y todos los anteriores |
