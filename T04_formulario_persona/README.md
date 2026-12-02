# T04 - Formulario de una persona

![Captura](captura.png)

## Objetivo

Capturar los datos de **una** persona (nombre, edad, teléfono y
dirección), validarlos y mostrarlos en una ficha. Es el paso previo a la
mini agenda de T05.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `formulario.c` | Formulario, validación y ficha |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -std=c99 -I../lib -o formulario formulario.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./formulario
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o formulario.exe formulario.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
.\formulario.exe
```

En los dos sistemas también puede usar `make run`.

## Uso

1. Haga clic en un campo para escribir. Vuelva a hacer clic (o pulse
   ENTER) para terminar.
2. Pulse **Guardar**. Si hay un error, aparece en rojo.
3. **Limpiar** vacía el formulario.

## Conceptos

### 1. El struct Persona

```c
typedef struct {
   char nombre[TAM_NOMBRE];
   int  edad;
   char telefono[TAM_TELEFONO];
   char direccion[TAM_DIRECCION];
} Persona;
```

### 2. Lógica separada de la interfaz

El archivo está dividido en dos partes:

| Parte | Funciones | ¿Usa raylib? |
|-------|-----------|--------------|
| Lógica | `Persona_vacia`, `Persona_validar`, `Es_telefono` | No |
| Interfaz | `Dibujar_formulario`, `Dibujar_ficha`, `Alternar_campo` | Sí |

Las funciones de lógica se pueden probar sin abrir ninguna ventana.

### 3. Todo por valor

Ninguna función usa punteros. Cada una recibe copias y **devuelve** su
resultado:

```c
Persona    Persona_vacia(void);                 /* devuelve una persona nueva   */
int        Persona_validar(Persona p);          /* devuelve VALIDA o un error   */
Formulario Dibujar_formulario(Formulario f);    /* devuelve el formulario nuevo */

form = Dibujar_formulario(form);
```

### 4. Códigos de error y un arreglo de mensajes

```c
enum { VALIDA, ERROR_NOMBRE, ERROR_EDAD, ERROR_TELEFONO, ERROR_DIRECCION };

const char MENSAJES[][TAM_MENSAJE] = { "Persona guardada correctamente", ... };

resultado = Persona_validar(form.p);
DrawText(MENSAJES[resultado], ...);
```

### 5. Recorrer una cadena con un índice

```c
while (texto[i] != '\0') {
   if (texto[i] < '0' || texto[i] > '9') return false;
   i++;
}
```

### 6. Copiar un struct

```c
guardada = form.p;   /* Copia los cuatro campos de una vez */
```

### 7. Un solo campo activo

El campo `campo_activo` del formulario guarda qué campo está en modo
edición (`CAMPO_NOMBRE`, `CAMPO_EDAD`, ...) o `SIN_CAMPO`. Así nunca hay
dos campos recibiendo teclas al mismo tiempo.

`GuiValueBox(..., &f.p.edad, ...)` pide `&` porque así funciona raygui;
nuestras funciones no usan punteros.

## Ejercicios

1. Agregue el campo `correo` y valide que contenga `@` (con un ciclo
   que recorra la cadena con un índice).
2. No permita nombres de menos de 3 letras (agregue un nuevo código de
   error y su mensaje).
3. Agregue un `GuiCheckBox` "Es estudiante" (campo `bool` en `Persona`).
