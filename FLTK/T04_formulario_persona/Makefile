# Makefile - FLTK/T04_formulario_persona
#
# Uso:   make          compila el programa
#        make run      compila y ejecuta
#        make clean    borra el ejecutable
#
# Ubuntu Linux: usa fltk-config para obtener las opciones de FLTK.
# Windows (PowerShell + MSYS2): use mingw32-make en lugar de make.

PROG     = formulario
SRCS     = formulario.cpp
CXX      = g++
CXXFLAGS = -Wall

ifeq ($(OS),Windows_NT)
    EXE     = $(PROG).exe
    LDLIBS  = -mwindows -lfltk -lole32 -luuid -lcomctl32 -lgdi32 -lws2_32 \
              -lcomdlg32 -lwinspool -lgdiplus
    RUN     = $(EXE)
    BORRAR  = del /Q
else
    EXE       = $(PROG)
    CXXFLAGS += $(shell fltk-config --cxxflags)
    LDLIBS    = $(shell fltk-config --ldflags)
    RUN       = ./$(EXE)
    BORRAR    = rm -f
endif

$(EXE): $(SRCS) $(wildcard *.h)
	$(CXX) $(CXXFLAGS) -o $(EXE) $(SRCS) $(LDLIBS)

run: $(EXE)
	$(RUN)

clean:
	$(BORRAR) $(EXE)

.PHONY: run clean
