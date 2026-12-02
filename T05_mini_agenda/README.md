# T05 - Mini agenda con lista enlazada simple

![Captura](captura.png)

## Objetivo

Construir una mini agenda que guarda personas (nombre, edad, teléfono y
dirección) en una **lista enlazada simple** hecha con punteros. La
interfaz permite agregar, buscar, ver, editar y eliminar personas.

Es el **único** tutorial con punteros, y solo en las funciones de la
lista (`Lista_...`). Las demás funciones trabajan por valor, igual que
en T01 a T04.

## Archivos

| Archivo | Contenido | ¿Usa raylib? |
|---------|-----------|--------------|
| `agenda.h` | Tipos `Persona` y `Nodo`, prototipos | No |
| `agenda.c` | Lógica: operaciones sobre la lista | No |
| `main.c` | Interfaz gráfica | Sí |
| `Makefile` | Compilación con `make` | - |

## Compilar y ejecutar

Ahora hay **dos** archivos `.c`, y los dos van en el comando.

**Ubuntu Linux (terminal)**

```bash
gcc -Wall -std=c99 -I../lib -o mini_agenda main.c agenda.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./mini_agenda
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
gcc -Wall -std=c99 -I../lib -I C:\raylib\raylib\src -o mini_agenda.exe main.c agenda.c -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
.\mini_agenda.exe
```

En los dos sistemas también puede usar `make run`.

## Uso

| Acción | Cómo |
|--------|------|
| Ver una persona | Clic en su nombre de la lista |
| Agregar | Llenar el formulario y pulsar **Agregar** |
| Editar | Seleccionar, pulsar **Editar**, cambiar datos y pulsar **Guardar cambios** |
| Eliminar | Seleccionar, pulsar **Eliminar** y confirmar |
| Buscar | Escribir parte del nombre y pulsar **Buscar** |

## La lista enlazada simple

```c
typedef struct Nodo {
   Persona      dato;   /* Datos de una persona                  */
   struct Nodo *sig;    /* Siguiente nodo, o NULL si es el último */
} Nodo;

Nodo *lista = NULL;     /* Lista vacía */
```

```
lista
  |
  v
+------------+-----+     +-------------+-----+     +--------------+------+
| Ana Torres | sig-+---->| Luis Quispe | sig-+---->| María Huamán | NULL |
+------------+-----+     +-------------+-----+     +--------------+------+
```

### Operaciones (agenda.c)

| Función | Qué hace | Recibe |
|---------|----------|--------|
| `Lista_insertar_final` | Crea un nodo con `malloc` y lo pone al final | `Nodo **` |
| `Lista_eliminar` | Quita el nodo de una posición y hace `free` | `Nodo **` |
| `Lista_liberar` | Libera todos los nodos | `Nodo **` |
| `Lista_obtener` | Devuelve una **copia** de la persona de una posición | `Nodo *` |
| `Lista_actualizar` | Reemplaza los datos de la persona de una posición | `Nodo *` |
| `Lista_contar` | Cuenta los nodos | `Nodo *` |
| `Lista_buscar` | Posición del primer nombre que contiene un texto | `Nodo *` |
| `Lista_nombres` | Llena un arreglo de punteros a los nombres (para la vista) | `Nodo *` |

### ¿Por qué a veces `Nodo **`?

Cuando se inserta en una lista vacía o se elimina el primer nodo, **la
cabeza cambia**. Para que la función pueda cambiar la variable `lista`
de `main`, necesita su dirección:

```c
Lista_insertar_final(&lista, persona);   /* &lista es de tipo Nodo ** */
```

| Expresión | Significado |
|-----------|-------------|
| `lista` | puntero al primer nodo (`Nodo *`) |
| `&lista` | dirección de la variable `lista` (`Nodo **`) |
| `*cabeza_p` | dentro de la función: la variable `lista` de `main` |

En T02 la función devolvía el nuevo valor con `return`. Aquí no basta:
`Lista_insertar_final` ya devuelve `true`/`false`, y además debe cambiar
la cabeza. Por eso recibe la dirección de la cabeza.

### Recorrer la lista

```c
for (actual = cabeza; actual != NULL; actual = actual->sig) {
   /* usar actual->dato */
}
```

### Eliminar un nodo

```
antes:     anterior -> actual -> siguiente
después:   anterior ----------> siguiente      free(actual)
```

## Lógica separada de la interfaz

`agenda.c` no conoce raylib. `main.c` solo llama a sus funciones. Por
eso la misma lógica podría usarse con una interfaz de consola.

Para editar, `main.c` trabaja con copias:

```c
form.p = Lista_obtener(lista, seleccion);        /* Copia de la lista al formulario */
/* ... el usuario cambia los datos ... */
Lista_actualizar(lista, seleccion, form.p);      /* Copia del formulario a la lista */
```

Las funciones de `main.c` (`Dibujar_formulario`, `Dibujar_ficha`,
`Alternar_campo`) reciben valores y devuelven el resultado, como en T04.
Los `&` que aparecen en `GuiListViewEx` y `GuiValueBox` son una regla
de raygui.

## Ejercicios

1. Escriba `bool Lista_insertar_inicio(Nodo **cabeza_p, Persona p)`.
2. Inserte en orden alfabético por nombre (pista: `strcmp`).
3. Haga que la búsqueda no distinga mayúsculas de minúsculas.
4. Guarde la agenda en un archivo de texto al salir y léala al iniciar
   (`fopen`, `fprintf`, `fscanf`).
