# T05 - Mini agenda con lista enlazada simple (GTK4)

![Captura](captura.png)

## Objetivo

Mini agenda que guarda personas (nombre, edad, teléfono y dirección) en una **lista enlazada simple**. Permite agregar, buscar, ver, editar y eliminar.

Es el **único** tutorial con punteros propios, y solo en las funciones de la lista (`Lista_...`).

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `agenda.h` | Tipos `Persona` y `Nodo`, prototipos |
| `agenda.c` | Lógica: la lista enlazada (no usa GTK) |
| `main.c` | Interfaz gráfica |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -o mini_agenda main.c agenda.c $(pkg-config --cflags --libs gtk4)
./mini_agenda
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
$gtk = (pkg-config --cflags --libs gtk4) -split ' '
gcc -Wall -o mini_agenda.exe main.c agenda.c $gtk
.\mini_agenda.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. La lógica es la misma de la versión raylib

`agenda.c` es el mismo archivo de `lib2_raylib-raygui/T05_mini_agenda/agenda.c`
(sin `Lista_nombres`, que solo necesitaba raygui). Vea el `README.md` de
la versión raylib para la explicación completa de la lista enlazada.

### 2. La lista en pantalla: GtkListBox

```c
gtk_list_box_remove_all(GTK_LIST_BOX(caja_lista));
for (i = 0; i < cantidad; i++)
   gtk_list_box_append(GTK_LIST_BOX(caja_lista),
                       gtk_label_new(Lista_obtener(lista, i).nombre));
```

Al hacer clic en una fila, GTK llama a `Al_seleccionar`, que obtiene la
posición con `gtk_list_box_row_get_index`.

### 3. La variable "actualizando"

Al vaciar y llenar el `GtkListBox`, GTK también avisa que cambió la
selección. Mientras `actualizando` es `true`, `Al_seleccionar` ignora
esos avisos.

### 4. Confirmar antes de eliminar

Igual que en T02: `GtkAlertDialog` no espera; la eliminación ocurre en
`Al_responder_eliminar` si la respuesta fue "Sí".

### 5. Liberar la memoria

Cuando se cierra la ventana, `g_application_run` termina y `main` llama
a `Lista_liberar(&lista)`.

## Ejercicios

1. Escriba `bool Lista_insertar_inicio(Nodo **cabeza_p, Persona p)`.
2. Inserte en orden alfabético por nombre (pista: `strcmp`).
3. Haga que la búsqueda no distinga mayúsculas de minúsculas.
4. Guarde la agenda en un archivo de texto al salir y léala al iniciar.
