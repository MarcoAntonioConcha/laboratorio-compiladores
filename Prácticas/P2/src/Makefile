# ─────────────────────────────────────────────────────────────
#  Makefile — Compilador C-1  (Analizador Léxico + Sintáctico)
#  Compatible con Linux (g++) y macOS (clang++ / Apple g++)
# ─────────────────────────────────────────────────────────────

CXX      = g++
LEX      = flex

# Flags base
CXXFLAGS = -std=c++17 -Wall -Wextra -I. -Iheaders

# Suprimir warnings conocidos del código generado por Flex y
# del campo privado 'ERROR' en Lexer.hpp (no son errores propios)
CXXFLAGS += -Wno-sign-compare -Wno-unused-private-field

# -lfl no es necesario: yywrap está definido en lexer.ll
LDFLAGS  =

TARGET   = parser
SRCS     = main.cpp Parser.cpp Lexer.cpp
OBJS     = $(SRCS:.cpp=.o)

# ── Regla principal ──────────────────────────────────────────
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# ── Generar Lexer.cpp desde lexer.ll ────────────────────────
Lexer.cpp: lexer.ll headers/Symbols.hpp headers/Lexer.hpp
	$(LEX) lexer.ll

# ── Compilar objetos ─────────────────────────────────────────
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ── Dependencias de cabeceras ────────────────────────────────
main.o:    main.cpp    headers/Lexer.hpp headers/Parser.hpp headers/Symbols.hpp
Parser.o:  Parser.cpp  headers/Parser.hpp headers/Lexer.hpp headers/Symbols.hpp
Lexer.o:   Lexer.cpp   headers/Lexer.hpp  headers/Symbols.hpp

# ── Pruebas rápidas ──────────────────────────────────────────
run: $(TARGET)
	./$(TARGET) pruebas/prueba_v1
	./$(TARGET) pruebas/prueba_v2
	./$(TARGET) pruebas/prueba_i1
	./$(TARGET) pruebas/prueba_i2

# ── Limpieza ─────────────────────────────────────────────────
clean:
	rm -f $(OBJS) $(TARGET) Lexer.cpp

.PHONY: all run clean