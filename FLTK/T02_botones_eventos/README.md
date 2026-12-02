# T02 - Botones y eventos (FLTK)

![Captura](captura.png)

## Objetivo

Responder a clics y teclas, y cambiar una variable con funciones que reciben **valores** y **devuelven** el resultado.

## Archivos

| Archivo | Contenido |
|---------|-----------|
| `contador.cpp` | Contador con botones, atajos de teclado y confirmación |
| `Makefile` | Compilación con `make` |

## Compilar y ejecutar

**Ubuntu Linux (terminal)**

```bash
g++ -Wall -o contador contador.cpp $(fltk-config --cxxflags --ldflags)
./contador
```

**Windows (PowerShell)**

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
g++ -Wall -o contador.exe contador.cpp -mwindows -lfltk -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 -lcomdlg32 -lwinspool -lgdiplus
.\contador.exe
```

Con make: `make run` en Ubuntu, `mingw32-make run` en Windows.

## Conceptos

### 1. Paso por valor y valor de retorno

```cpp
int Incrementar(int contador, int maximo) {
   if (contador < maximo)
      contador++;          /* Cambia la COPIA local */
   return contador;        /* Devuelve el nuevo valor */
}

contador_actual = Incrementar(contador_actual, VALOR_MAXIMO);
```

### 2. Teclado con atajos (shortcut)

```cpp
mas->shortcut(FL_Up);      /* La tecla ARRIBA "pulsa" el botón +1 */
```

Así el mismo callback atiende el clic y la tecla. `Fl::event()` dice
cuál fue: `FL_SHORTCUT` si fue una tecla.

### 3. Pedir confirmación

```cpp
int respuesta = fl_choice("¿Reiniciar el contador?", "No", "Sí", NULL);
```

`fl_choice` abre una ventana, **espera** la respuesta y devuelve 0
(primer botón) o 1 (segundo botón).

### 4. Textos que cambian: copy_label

`label("texto")` guarda solo la dirección del texto. Si el texto se arma
en un arreglo que luego cambia, se usa `copy_label(texto)`, que guarda
una copia.

## Ejercicios

1. Agregue botones "+10" y "-10" con atajos `FL_Right` y `FL_Left`.
2. Cambie `Incrementar` para que reciba el paso: `Incrementar(contador_actual, 5, VALOR_MAXIMO)`.
3. Escriba `int Limitar(int valor, int minimo, int maximo)` y úsela en `Incrementar` y `Decrementar`.
