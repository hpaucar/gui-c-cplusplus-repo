# Ejercicios GUI

Cinco ejercicios para practicar lo aprendido en los tutoriales T01 a
T05. Van de **fácil** a **difícil**. Cada uno tiene una pequeña
**lógica de negocio**: reglas, cálculos y validaciones que el programa
debe cumplir.

Puede resolverlos con la biblioteca que prefiera:
[raylib-raygui](../lib2_raylib-raygui/), [FLTK](../lib1_FLTK/) o [GTK4](../lib3_GTK4/).

| N.º | Ejercicio | Nivel | Tutoriales base | Nuevo en este ejercicio |
|-----|-----------|-------|-----------------|-------------------------|
| 1 | Control de aforo | ★☆☆☆☆ Fácil | T01, T02 | Límites y estados con colores |
| 2 | Nota final del curso | ★★☆☆☆ Fácil-medio | T02, T03 | Promedio ponderado y redondeo |
| 3 | Boleta de venta | ★★★☆☆ Medio | T03, T04 | Descuentos, IGV y un `struct` resultado |
| 4 | Cuenta de ahorros | ★★★★☆ Medio-difícil | T04 | Arreglo de movimientos dentro de un `struct` |
| 5 | Biblioteca con préstamos | ★★★★★ Difícil | T05 | Lista enlazada ordenada y estados |

---

## Reglas para todos los ejercicios

1. **Programación estructurada**: funciones, `struct`, arreglos. No se
   crean clases.
2. **Paso por valor** en los ejercicios 1 a 4: las funciones reciben
   copias y devuelven el resultado con `return`.
3. **Punteros solo en la lista enlazada** del ejercicio 5.
4. **Lógica separada de la interfaz**: las funciones de negocio no usan
   raylib, FLTK ni GTK. Se deben poder probar sin abrir una ventana.
5. **Comentarios al estilo Pacheco** en cada archivo y cada función
   (`Archivo`, `Propósito`, `Compilar`, `Uso`, ... / `Función`,
   `Propósito`, `Args entrada`, `Valor retorno`).
6. Todos los textos de la ventana en **español**.

### Entrega

```
apellido_nombre/
├── E1_control_aforo/
│   ├── aforo.c          (o .cpp si usa FLTK)
│   ├── Makefile
│   ├── README.md        (cómo compilar en Ubuntu y Windows)
│   └── captura.png
├── E2_nota_final/
└── ...
```

---

## Ejercicio 1 - Control de aforo ★☆☆☆☆

**Base:** T01 (ventana y botones) y T02 (contador y eventos).

Una sala de laboratorio tiene un **aforo máximo de 30 personas**. El
encargado pulsa un botón cada vez que alguien entra o sale.

### Interfaz

- Botón **Entra** (+1) y botón **Sale** (-1).
- Número grande con las personas dentro.
- Texto con el porcentaje de ocupación.
- Texto de estado con color.
- Botón **Reiniciar** con confirmación.

### Reglas de negocio

| Regla | Detalle |
|-------|---------|
| R1 | Las personas dentro nunca son menos de 0 ni más que el aforo. |
| R2 | Si la sala está llena, "Entra" no suma y se muestra "Sala llena". |
| R3 | Porcentaje = personas × 100 / aforo (entero). |
| R4 | Estado: **LIBRE** (verde) si el porcentaje es menor que 50; **MODERADO** (amarillo) de 50 a 79; **CASI LLENO** (rojo) de 80 a 100. |

### Funciones sugeridas

```c
int Registrar_entrada(int personas, int aforo);   /* devuelve el nuevo valor */
int Registrar_salida(int personas);
int Porcentaje(int personas, int aforo);
int Estado_aforo(int porcentaje);                  /* LIBRE, MODERADO o CASI_LLENO */
```

### Casos de prueba

| Personas | Acción | Resultado esperado |
|----------|--------|--------------------|
| 0 | Sale | 0 (no baja de cero) |
| 14 | Entra | 15, 50 %, MODERADO |
| 23 | Entra | 24, 80 %, CASI LLENO |
| 30 | Entra | 30, mensaje "Sala llena" |

**Reto extra:** un `GuiSpinner` / `Fl_Spinner` / `GtkSpinButton` para
cambiar el aforo (10 a 100). Si el nuevo aforo es menor que las
personas dentro, no se permite el cambio.

---

## Ejercicio 2 - Nota final del curso ★★☆☆☆

**Base:** T02 (funciones por valor) y T03 (controles de entrada).

Un docente quiere calcular la nota final de un estudiante en
**escala vigesimal (0 a 20)**.

### Interfaz

- Cuatro controles numéricos (slider o spinner), de 0 a 20:
  **Práctica 1**, **Práctica 2**, **Examen parcial**, **Examen final**.
- Texto con el promedio de prácticas y la nota final.
- Texto de condición con color.
- Una barra o texto que diga cuántos puntos le faltan para aprobar.

### Reglas de negocio

| Regla | Detalle |
|-------|---------|
| R1 | Promedio de prácticas (PP) = (P1 + P2) / 2. |
| R2 | Nota final = 0,30 × PP + 0,30 × EP + 0,40 × EF. |
| R3 | La nota final se **redondea** al entero más cercano (10,5 → 11). |
| R4 | Condición: **APROBADO** si la nota final redondeada es 11 o más. |
| R5 | Si está desaprobado y la nota es 8, 9 o 10, la condición es **SUSTITUTORIO**. Con 7 o menos: **DESAPROBADO**. |
| R6 | Puntos que faltan = 11 − nota final (0 si ya aprobó). |

### Funciones sugeridas

```c
double Promedio_practicas(int p1, int p2);
double Nota_final(double pp, int ep, int ef);
int    Redondear(double nota);
int    Condicion(int nota_redondeada);   /* APROBADO, SUSTITUTORIO o DESAPROBADO */
int    Puntos_faltantes(int nota_redondeada);
```

### Casos de prueba

| P1 | P2 | EP | EF | Nota final | Redondeada | Condición |
|----|----|----|----|------------|------------|-----------|
| 20 | 20 | 20 | 20 | 20,0 | 20 | APROBADO |
| 10 | 12 | 10 | 11 | 10,7 | 11 | APROBADO |
| 8 | 10 | 9 | 10 | 9,4 | 9 | SUSTITUTORIO |
| 5 | 5 | 6 | 4 | 4,9 | 5 | DESAPROBADO |

**Reto extra:** mostrar qué nota mínima necesita en el examen final para
aprobar, con las otras tres notas fijas (si no es posible, decirlo).

---

## Ejercicio 3 - Boleta de venta ★★★☆☆

**Base:** T03 (combo / desplegable) y T04 (formulario y validación).

Una librería del campus vende un producto por boleta.

### Interfaz

- Campos: **Producto** (texto), **Precio unitario** (S/), **Cantidad**.
- Desplegable **Tipo de cliente**: Público general, Estudiante, Docente.
- Botón **Calcular** y botón **Nueva boleta**.
- Panel "Boleta" con: subtotal, descuento, base imponible, IGV y total.

### Reglas de negocio

| Regla | Detalle |
|-------|---------|
| R1 | El producto es obligatorio; el precio debe ser mayor que 0; la cantidad, entre 1 y 100. |
| R2 | Subtotal = precio × cantidad. |
| R3 | Descuento por tipo de cliente: Estudiante 10 %, Docente 5 %, Público 0 %. |
| R4 | Si la cantidad es 10 o más, se suma un **5 % adicional** de descuento por volumen. |
| R5 | Base imponible = subtotal − descuento. |
| R6 | IGV = 18 % de la base imponible. Total = base + IGV. |
| R7 | Todos los montos se muestran con 2 decimales: `S/ 12.50`. |

### Datos y funciones sugeridas

```c
typedef struct {
   char   producto[40];
   double precio;
   int    cantidad;
   int    tipo_cliente;     /* PUBLICO, ESTUDIANTE, DOCENTE */
} Venta;

typedef struct {
   double subtotal, descuento, base, igv, total;
} Boleta;

int    Venta_validar(Venta v);              /* VALIDA o código de error */
double Porcentaje_descuento(Venta v);       /* 0.0, 0.05, 0.10, 0.15 ... */
Boleta Calcular_boleta(Venta v);            /* devuelve el struct lleno  */
```

### Casos de prueba

| Precio | Cantidad | Cliente | Descuento | Total |
|--------|----------|---------|-----------|-------|
| 10.00 | 2 | Público | 0.00 | 23.60 |
| 10.00 | 2 | Estudiante | 2.00 | 21.24 |
| 5.00 | 10 | Docente | 5.00 (10 %) | 53.10 |
| 0.00 | 3 | Público | — | Error: precio |

**Reto extra:** que la boleta tenga un número correlativo (B001-00001,
B001-00002, ...) que aumenta con cada boleta calculada.

---

## Ejercicio 4 - Cuenta de ahorros ★★★★☆

**Base:** T04 (formulario, validación, `struct` por valor).

Simular una cuenta de ahorros con depósitos, retiros y el historial de
los **últimos 5 movimientos**.

### Interfaz

- Datos de la cuenta: titular y número de cuenta (se ingresan al inicio).
- Campo **Monto** y botones **Depositar** y **Retirar**.
- Texto con el saldo actual.
- Lista o 5 etiquetas con los últimos movimientos (tipo, monto, saldo).
- Mensaje de error o de éxito.

### Reglas de negocio

| Regla | Detalle |
|-------|---------|
| R1 | El monto debe ser mayor que 0. |
| R2 | Un retiro no puede dejar el saldo en negativo. |
| R3 | Máximo **S/ 1000** por retiro. |
| R4 | Máximo **3 retiros** por sesión; el cuarto se rechaza. |
| R5 | Cada operación aceptada se guarda en el historial. Si ya hay 5, se borra el más antiguo (los demás se corren una posición). |
| R6 | Las operaciones rechazadas **no** cambian el saldo ni el historial. |

### Datos y funciones sugeridas

```c
#define MAX_MOVIMIENTOS 5

typedef struct {
   char   tipo;          /* 'D' depósito, 'R' retiro */
   double monto;
   double saldo_final;
} Movimiento;

typedef struct {
   char       titular[50];
   char       numero[20];
   double     saldo;
   int        retiros_hechos;
   Movimiento historial[MAX_MOVIMIENTOS];
   int        cantidad_mov;
} Cuenta;

int    Validar_retiro(Cuenta c, double monto);        /* OK o código de error */
Cuenta Depositar(Cuenta c, double monto);             /* devuelve la cuenta nueva */
Cuenta Retirar(Cuenta c, double monto);
Cuenta Agregar_movimiento(Cuenta c, Movimiento m);    /* corre el arreglo si está lleno */
```

Como `Cuenta` se pasa **por valor**, cada operación se usa así:

```c
cuenta = Depositar(cuenta, monto);
```

### Casos de prueba

| Saldo | Operación | Resultado esperado |
|-------|-----------|--------------------|
| 0.00 | Depositar 500 | Saldo 500.00, 1 movimiento |
| 500.00 | Retirar 600 | Error: saldo insuficiente |
| 2000.00 | Retirar 1200 | Error: máximo S/ 1000 por retiro |
| 2000.00 | 4.º retiro de 100 | Error: máximo 3 retiros |
| (5 movimientos) | Depositar 10 | Se borra el más antiguo; quedan 5 |

**Reto extra:** botón **Transferir** a una segunda cuenta que se muestra
en la misma ventana (dos variables `Cuenta`).

---

## Ejercicio 5 - Biblioteca con préstamos ★★★★★

**Base:** T05 (lista enlazada simple). Es el único ejercicio con
punteros, y solo en las funciones de la lista.

La biblioteca de la facultad registra sus libros y los préstamos.

### Interfaz

- Lista de libros (código y título) con un indicador de estado:
  `[D]` disponible o `[P]` prestado.
- Ficha del libro seleccionado.
- Formulario: **Código**, **Título**, **Autor**, **Año**.
- Botones: **Agregar**, **Eliminar**, **Prestar**, **Devolver**, **Buscar por código**.
- Contadores: total de libros, disponibles y prestados.

### Reglas de negocio

| Regla | Detalle |
|-------|---------|
| R1 | El código tiene el formato `L` + 4 dígitos (ejemplo: `L0042`) y es **único**. |
| R2 | Título y autor obligatorios; año entre 1450 y el año actual. |
| R3 | La lista se mantiene **ordenada por código** (insertar en su lugar, no al final). |
| R4 | Solo se puede prestar un libro **disponible**, y solo devolver uno **prestado**. |
| R5 | No se puede eliminar un libro **prestado**. |
| R6 | Al prestar se pide el nombre del lector (campo de texto) y se guarda en el libro. Al devolver, se borra. |

### Datos y funciones sugeridas

```c
typedef struct {
   char codigo[6];
   char titulo[60];
   char autor[50];
   int  anio;
   bool prestado;
   char lector[50];
} Libro;

typedef struct Nodo {
   Libro        dato;
   struct Nodo *sig;
} Nodo;

/* Libro: por valor */
bool  Codigo_valido(const char codigo[]);
int   Libro_validar(Libro l);
Libro Libro_prestar(Libro l, const char lector[]);
Libro Libro_devolver(Libro l);

/* Lista: punteros */
bool  Lista_insertar_ordenado(Nodo **cabeza_p, Libro l);
int   Lista_buscar_codigo(Nodo *cabeza, const char codigo[]);
Libro Lista_obtener(Nodo *cabeza, int posicion);
bool  Lista_actualizar(Nodo *cabeza, int posicion, Libro l);
bool  Lista_eliminar(Nodo **cabeza_p, int posicion);
int   Lista_contar_prestados(Nodo *cabeza);
void  Lista_liberar(Nodo **cabeza_p);
```

### Casos de prueba

| Acción | Resultado esperado |
|--------|--------------------|
| Agregar L0005, L0001, L0003 | La lista muestra L0001, L0003, L0005 |
| Agregar L0003 otra vez | Error: código repetido |
| Agregar código `42` | Error: formato de código |
| Prestar L0003 a "Ana" | Estado `[P]`, prestados = 1 |
| Eliminar L0003 | Error: el libro está prestado |
| Devolver L0003 y eliminarlo | Lista: L0001, L0005 |

**Reto extra:** guardar la biblioteca en `biblioteca.txt` al salir y
cargarla al iniciar (`fopen`, `fprintf`, `fscanf`).

---

## Rúbrica sugerida (por ejercicio, 20 puntos)

| Criterio | Puntos |
|----------|--------|
| Compila sin errores ni advertencias (`-Wall`) | 2 |
| Cumple todas las reglas de negocio | 6 |
| Pasa los casos de prueba de la tabla | 4 |
| Lógica separada de la interfaz; paso por valor (punteros solo en la lista) | 4 |
| Comentarios estilo Pacheco y nombres claros | 2 |
| README con comandos para Ubuntu y Windows, y captura | 2 |
