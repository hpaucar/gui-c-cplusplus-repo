# T05 - Mini agenda con lista enlazada simple

![Captura](captura.png)

## Objetivo

Construir una mini agenda que guarda personas (nombre, edad, teléfono y
dirección) en una **lista enlazada simple** hecha con punteros. La
interfaz permite agregar, buscar, ver, editar y eliminar personas.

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
| `Lista_obtener` | Devuelve un puntero a la persona de una posición | `Nodo *` |
| `Lista_contar` | Cuenta los nodos | `Nodo *` |
| `Lista_buscar` | Posición del primer nombre que contiene un texto | `Nodo *` |
| `Lista_nombres` | Llena un arreglo de punteros a los nombres (para la vista) | `Nodo *` |

### ¿Por qué a veces `Nodo **`?

Cuando se inserta en una lista vacía o se elimina el primer nodo, **la
cabeza cambia**. Para que la función pueda cambiar la variable `lista`
de `main`, necesita su dirección:

```c
Lista_insertar_final(&lista, &persona);   /* &lista es de tipo Nodo ** */
```

Es la misma idea de T02 (`int *`), pero ahora la variable que se
modifica es un puntero.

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

Para editar, `main.c` pide un puntero a la persona dentro del nodo y
escribe sobre ella:

```c
Persona *elegida = Lista_obtener(lista, seleccion);
*elegida = borrador;           /* Cambia los datos dentro de la lista */
```

## Ejercicios

1. Escriba `Lista_insertar_inicio(Nodo **cabeza_p, const Persona *p)`.
2. Inserte en orden alfabético por nombre (pista: `strcmp`).
3. Haga que la búsqueda no distinga mayúsculas de minúsculas.
4. Guarde la agenda en un archivo de texto al salir y léala al iniciar
   (`fopen`, `fprintf`, `fscanf`).
