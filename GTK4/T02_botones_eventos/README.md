# T02 - Botones y eventos (GTK4)

![Captura](captura.png)

## Objetivo

Responder a clics, teclas y movimiento del ratón, y cambiar una variable con funciones que reciben **valores** y **devuelven** el resultado.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `contador.c` | Contador con botones, teclado, ratón y confirmación |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -o contador contador.c $(pkg-config --cflags --libs gtk4)
./contador
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
$gtk = (pkg-config --cflags --libs gtk4) -split ' '
gcc -Wall -o contador.exe contador.c $gtk
.\contador.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. Paso por valor y valor de retorno

```c
int Incrementar(int contador, int maximo) {
   if (contador < maximo)
      contador++;          /* Cambia la COPIA local */
   return contador;        /* Devuelve el nuevo valor */
}

contador_actual = Incrementar(contador_actual, VALOR_MAXIMO);
```

### 2. Controladores de eventos

El teclado y el ratón se escuchan con controladores que se agregan a la
ventana:

```c
teclado = gtk_event_controller_key_new();
g_signal_connect(teclado, "key-pressed", G_CALLBACK(Al_pulsar_tecla), NULL);
gtk_widget_add_controller(ventana, teclado);
```

`Al_pulsar_tecla` compara la tecla con `GDK_KEY_Up`, `GDK_KEY_Down` y
`GDK_KEY_r`.

### 3. Confirmación con GtkAlertDialog

`GtkAlertDialog` **no espera** la respuesta: el programa sigue y, cuando
el usuario pulsa "Sí" o "No", GTK llama a `Al_responder_reinicio`. Ahí
se lee la respuesta (0 = "No", 1 = "Sí").

## Ejercicios

1. Agregue botones "+10" y "-10" y las teclas DERECHA e IZQUIERDA (`GDK_KEY_Right`, `GDK_KEY_Left`).
2. Cambie `Incrementar` para que reciba el paso.
3. Escriba `int Limitar(int valor, int minimo, int maximo)` y úsela en `Incrementar` y `Decrementar`.
