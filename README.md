# gui-c-cplusplus-repo

Repositorio para aprender a construir interfaces gráficas (GUI) en
**C** y **C++**.

Las **mismas cinco aplicaciones** están hechas con tres bibliotecas
distintas. Cada estudiante elige la que le resulte más cómoda.

## Contenido

| Carpeta | Lenguaje | Biblioteca | Estilo de programa |
|---------|----------|------------|--------------------|
| [FLTK](lib1_FLTK/) | C++ en estilo estructurado | FLTK 1.3 / 1.4 | Eventos y *callbacks*, posiciones (x, y) |
| [raylib-raygui](lib2_raylib-raygui/) | C (C99) | raylib 5.5 + raygui 4.0 | Ciclo que dibuja 60 veces por segundo |
| [GTK4](lib3_GTK4/) | C | GTK 4.12 o más nuevo | Eventos y *callbacks*, cajas y rejillas |

## Los cinco tutoriales (en cada carpeta)

| Tutorial | Aplicación |
|----------|-----------|
| `T01_hola_mundo` | Ventana, texto y un botón que muestra un saludo |
| `T02_botones_eventos` | Contador con botones, teclado y confirmación |
| `T03_controles_entrada` | Controles de entrada y una figura que cambia |
| `T04_formulario_persona` | Formulario de una persona con validación |
| `T05_mini_agenda` | Mini agenda (nombre, edad, teléfono, dirección) con **lista enlazada simple** |

## Ejercicios

En [ejercicios-GUI](zejercicios-GUI/) hay **5 ejercicios** con lógica de
negocio, de fácil a difícil (control de aforo, nota final, boleta de
venta, cuenta de ahorros y biblioteca con lista enlazada). Se resuelven
con cualquiera de las tres bibliotecas.

## ¿Cuál elegir?

| | raylib + raygui | FLTK | GTK4 |
|---|---|---|---|
| Lenguaje | C | C++ (usado como C) | C |
| Instalación en Windows | Muy fácil (un instalador) | MSYS2 | MSYS2 |
| Cómo se piensa el programa | Un ciclo que redibuja todo | Espera eventos | Espera eventos |
| Ubicar widgets | Coordenadas (x, y) | Coordenadas (x, y) | Cajas y rejillas |
| Aspecto | Propio de raylib | Clásico | Moderno (escritorio GNOME) |
| Bueno también para | Juegos y simulaciones | Programas pequeños y rápidos | Aplicaciones de escritorio en Linux |

## Reglas comunes

- **Programación estructurada**: funciones, `struct`, arreglos. Sin
  programación orientada a objetos en la lógica.
- **Paso por valor** en T01 a T04: las funciones reciben copias y
  devuelven el resultado con `return`.
- **Punteros solo en la lista enlazada** de T05 (`Nodo *`, `Nodo **`).
  Los manejadores de widgets (`Fl_Button *`, `GtkWidget *`) y algunos
  `&` de raygui son reglas de cada biblioteca, no de nuestras funciones.
- La **lógica** (validar una persona, la lista enlazada) es el mismo
  código en las tres carpetas; solo cambia la interfaz.
- Comentarios al estilo de **Peter Pacheco** en cada archivo y función.
- Comandos para **Ubuntu Linux** y **Windows (PowerShell)** en cada
  `README.md`.

## Cómo empezar

```bash
git clone https://github.com/hpaucar/gui-c-cplusplus-repo.git
cd gui-c-cplusplus-repo
```

Entre a la carpeta de la biblioteca elegida y siga su `README.md`.

## Público

Estudiantes del primer ciclo que conocen la programación estructurada
en C.
