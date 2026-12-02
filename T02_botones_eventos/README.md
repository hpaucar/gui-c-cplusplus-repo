# T02 - Botones y eventos

![Captura](captura.png)

## Objetivo

Responder a **eventos** del ratón (botones de raygui) y del teclado, y
cambiar una variable usando funciones que reciben **valores** y
**devuelven** el resultado.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `contador.c` | Contador con botones, teclado y confirmación |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -std=c99 -I../lib -o contador contador.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./contador
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o contador.exe contador.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
.\contador.exe
```

En los dos sistemas también puede usar `make run`.

## Conceptos

### 1. Paso por valor y valor de retorno

```c
int Incrementar(int contador, int maximo) {
   if (contador < maximo)
      contador++;          /* Cambia la COPIA local */
   return contador;        /* Devuelve el nuevo valor */
}

contador = Incrementar(contador, VALOR_MAXIMO);
```

La función recibe una **copia** de `contador`. Cambiar la copia no
cambia la variable de `main`. Por eso la función **devuelve** el nuevo
valor y `main` lo guarda con una asignación.

Si se escribe solo `Incrementar(contador, VALOR_MAXIMO);` (sin
`contador =`), el resultado se pierde y el contador no cambia.

### 2. Eventos del teclado

```c
if (IsKeyPressed(KEY_UP)) Incrementar(&contador, VALOR_MAXIMO);
```

`IsKeyPressed` es verdadero solo en el frame en que se pulsa la tecla.
`IsKeyDown` sería verdadero mientras la tecla siga presionada.

### 3. Ventana de confirmación

`GuiMessageBox` devuelve `-1` mientras nadie responde, `0` si se cierra
con la X, y `1`, `2`, ... según el botón pulsado (`"Sí;No"`).
`GuiLock()` / `GuiUnlock()` desactivan los demás botones mientras la
ventana está abierta.

## Ejercicios

1. Agregue botones "+10" y "-10".
2. Cambie `Incrementar` para que reciba el paso: `contador = Incrementar(contador, 5, VALOR_MAXIMO);`.
3. Escriba `int Limitar(int valor, int minimo, int maximo)` y úsela
   dentro de `Incrementar` y `Decrementar`.
