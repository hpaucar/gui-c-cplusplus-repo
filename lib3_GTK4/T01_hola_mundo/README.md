# T01 - Hola Mundo con GTK4

![Captura](captura.png)

## Objetivo

Crear una aplicación GTK4 con una ventana, texto y un **botón** que responde con un *callback*.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `hola_mundo.c` | Programa completo |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -o hola_mundo hola_mundo.c $(pkg-config --cflags --libs gtk4)
./hola_mundo
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
$gtk = (pkg-config --cflags --libs gtk4) -split ' '
gcc -Wall -o hola_mundo.exe hola_mundo.c $gtk
.\hola_mundo.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. El esqueleto de todo programa GTK4

```c
int main(int argc, char *argv[]) {
   GtkApplication *app = gtk_application_new("pe.edu.unmsm.fisi.t01",
                                             G_APPLICATION_DEFAULT_FLAGS);
   g_signal_connect(app, "activate", G_CALLBACK(Al_activar), NULL);
   int estado = g_application_run(G_APPLICATION(app), argc, argv);
   g_object_unref(app);
   return estado;
}
```

`g_application_run` arranca la aplicación y llama a `Al_activar`, donde
se crean la ventana y los widgets.

### 2. Cajas en lugar de coordenadas

GTK no usa posiciones (x, y). Los widgets se ponen dentro de **cajas**:

```c
caja = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);   /* uno debajo del otro */
gtk_box_append(GTK_BOX(caja), titulo);
gtk_box_append(GTK_BOX(caja), boton);
```

### 3. Señales y callbacks

```c
g_signal_connect(boton, "clicked", G_CALLBACK(Al_pulsar_saludar), NULL);
```

Cuando el botón emite la señal `"clicked"`, GTK llama a
`Al_pulsar_saludar`.

### 4. Texto con formato

`gtk_label_set_markup` acepta un formato parecido a HTML:
`<span size='40pt' foreground='#1e50a0'>¡Hola Mundo!</span>`.

## Ejercicios

1. Cambie el color y el tamaño de "¡Hola Mundo!" en el `<span>`.
2. Agregue un botón "Salir" que cierre la ventana (`gtk_window_close`).
3. Muestre en una etiqueta cuántas veces se pulsó "Saludar".
