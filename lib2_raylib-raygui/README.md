# raylib + raygui (C)

Tutoriales para aprender interfaces gráficas (GUI) en **C** con
[raylib](https://www.raylib.com/) y [raygui](https://github.com/raysan5/raygui).

Están pensados para estudiantes del **primer ciclo** que conocen la
**programación estructurada en C**: variables, `if`, `while`, `for`,
funciones, arreglos, `struct` y punteros básicos. **No se usa
programación orientada a objetos.**

## Ruta de aprendizaje

| Tutorial | Qué se aprende | Widgets de raygui |
|----------|----------------|-------------------|
| [T01_hola_mundo](T01_hola_mundo/) | Ventana, ciclo principal, primer botón | `GuiLabel`, `GuiButton` |
| [T02_botones_eventos](T02_botones_eventos/) | Eventos de ratón y teclado, paso por valor y `return` | `GuiButton`, `GuiMessageBox`, `GuiStatusBar` |
| [T03_controles_entrada](T03_controles_entrada/) | Widgets de entrada, `struct` por valor | `GuiTextBox`, `GuiSlider`, `GuiSpinner`, `GuiComboBox`, `GuiCheckBox`, `GuiToggle` |
| [T04_formulario_persona](T04_formulario_persona/) | Formulario de una persona y validación | `GuiTextBox`, `GuiValueBox`, `GuiPanel`, `GuiGroupBox` |
| [T05_mini_agenda](T05_mini_agenda/) | Mini agenda con **lista enlazada simple** (punteros) | `GuiListViewEx` y todos los anteriores |

**Regla de los punteros:** en T01 a T04 todas nuestras funciones
reciben sus argumentos **por valor** y devuelven el resultado con
`return`. Los punteros aparecen solo en T05, y solo en las funciones de
la lista enlazada. Algunos widgets de raygui piden `&variable`: es una
regla de la biblioteca, no de nuestras funciones.

Cada carpeta tiene su código, su `Makefile`, su `README.md` y una
captura de pantalla (`captura.png`).

## Estructura del repositorio

```
raylib-raygui/
├── lib/
│   └── raygui.h               <- raygui 4.0 (un solo archivo, licencia zlib)
├── T01_hola_mundo/
├── T02_botones_eventos/
├── T03_controles_entrada/
├── T04_formulario_persona/
└── T05_mini_agenda/
```

`raygui.h` ya está incluido en `lib/`. Solo hay que instalar **raylib 5.5**.

## Instalación de raylib

### Ubuntu Linux

Abra una terminal y ejecute:

```bash
sudo apt update
sudo apt install build-essential git libasound2-dev libx11-dev libxrandr-dev \
     libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev \
     libwayland-dev libxkbcommon-dev

git clone --depth 1 --branch 5.5 https://github.com/raysan5/raylib.git
cd raylib/src
make PLATFORM=PLATFORM_DESKTOP
sudo make install
```

Esto copia `raylib.h` en `/usr/local/include` y `libraylib.a` en `/usr/local/lib`.

### Windows (PowerShell)

1. Descargue el instalador de raylib 5.5 desde <https://raysan5.itch.io/raylib>
   (botón *Download Now*).
2. Instálelo en la carpeta por defecto: `C:\raylib`. El instalador trae
   el compilador **gcc** y **make** (w64devkit).
3. En cada nueva ventana de PowerShell, agregue el compilador al `PATH`:

```powershell
$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
gcc --version
```

Si `gcc --version` muestra la versión, todo está listo.

## Compilar y ejecutar un tutorial

Entre a la carpeta del tutorial. Por ejemplo, para T01:

**Ubuntu Linux**

```bash
cd lib2_raylib-raygui/T01_hola_mundo
gcc -Wall -std=c99 -I../lib -o hola_mundo hola_mundo.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./hola_mundo
```

**Windows (PowerShell)**

```powershell
cd lib2_raylib-raygui/T01_hola_mundo
gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o hola_mundo.exe hola_mundo.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
.\hola_mundo.exe
```

**Con make (en los dos sistemas)**

```bash
make        # compila
make run    # compila y ejecuta
make clean  # borra el ejecutable
```

## Estilo del código

- Cada archivo empieza con un comentario de cabecera al estilo de
  **Peter Pacheco** (*An Introduction to Parallel Programming*):
  `Archivo`, `Propósito`, `Compilar`, `Uso`, `Entrada`, `Salida`, `Notas`.
- Cada función tiene su propio comentario: `Función`, `Propósito`,
  `Args entrada`, `Args salida`, `Valor retorno`.
- Los prototipos se declaran antes de `main` y las funciones se
  definen después.
- La lógica (datos y reglas) va separada de la interfaz (dibujo y
  widgets).

## Versiones usadas

- raylib 5.5
- raygui 4.0
- gcc con el estándar C99
