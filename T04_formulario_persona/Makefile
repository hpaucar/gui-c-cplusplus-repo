# Makefile - T04_formulario_persona
#
# Uso:   make          compila el programa
#        make run      compila y ejecuta
#        make clean    borra el ejecutable
#
# Funciona en Ubuntu Linux y en Windows (PowerShell con el gcc y el
# make del instalador de raylib: C:\raylib\w64devkit\bin).
# Si raylib está en otra carpeta:  make RAYLIB_DIR=/ruta/a/raylib/src

PROG   = formulario
SRCS   = formulario.c
CC     = gcc
CFLAGS = -Wall -std=c99 -I../lib

ifeq ($(OS),Windows_NT)
    RAYLIB_DIR ?= C:/raylib/raylib/src
    EXE     = $(PROG).exe
    LDLIBS  = -lraylib -lopengl32 -lgdi32 -lwinmm
else
    EXE     = $(PROG)
    LDLIBS  = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

ifdef RAYLIB_DIR
    CFLAGS  += -I$(RAYLIB_DIR)
    LDFLAGS += -L$(RAYLIB_DIR)
endif

$(EXE): $(SRCS) $(wildcard *.h)
	$(CC) $(CFLAGS) -o $(EXE) $(SRCS) $(LDFLAGS) $(LDLIBS)

run: $(EXE)
	./$(EXE)

clean:
	rm -f $(EXE)

.PHONY: run clean
