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
| Lógica | `Persona_limpiar`, `Persona_validar`, `Es_telefono` | No |
| Interfaz | `Dibujar_formulario`, `Dibujar_ficha`, `Alternar_campo` | Sí |

Las funciones de lógica se pueden probar sin abrir ninguna ventana.

### 3. Recorrer una cadena con un puntero

```c
for (c = texto; *c != '\0'; c++) {
   if (*c < '0' || *c > '9') return false;
   largo++;
}
```

### 4. Copiar un struct

```c
guardada = borrador;   /* Copia los cuatro campos de una vez */
```

### 5. Un solo campo activo

La variable `campo_activo` guarda qué campo está en modo edición
(`CAMPO_NOMBRE`, `CAMPO_EDAD`, ...) o `SIN_CAMPO`. Así nunca hay dos
campos recibiendo teclas al mismo tiempo.

## Ejercicios

1. Agregue el campo `correo` y valide que contenga `@` (pista: `strchr`).
2. No permita nombres de menos de 3 letras.
3. Agregue un `GuiCheckBox` "Es estudiante" (campo `bool` en `Persona`).
