# Makefile - GTK4/T04_formulario_persona
#
# Uso:   make          compila el programa
#        make run      compila y ejecuta
#        make clean    borra el ejecutable
#
# Usa pkg-config para obtener las opciones de GTK4.
# Windows (PowerShell + MSYS2): use mingw32-make en lugar de make.

PROG   = formulario
SRCS   = formulario.c
CC     = gcc
CFLAGS = -Wall $(shell pkg-config --cflags gtk4)
LDLIBS = $(shell pkg-config --libs gtk4) -lm

ifeq ($(OS),Windows_NT)
    EXE    = $(PROG).exe
    RUN    = $(EXE)
    BORRAR = del /Q
else
    EXE    = $(PROG)
    RUN    = ./$(EXE)
    BORRAR = rm -f
endif

$(EXE): $(SRCS) $(wildcard *.h)
	$(CC) $(CFLAGS) -o $(EXE) $(SRCS) $(LDLIBS)

run: $(EXE)
	$(RUN)

clean:
	$(BORRAR) $(EXE)

.PHONY: run clean
