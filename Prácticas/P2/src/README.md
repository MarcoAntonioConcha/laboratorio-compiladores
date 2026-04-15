# Analizador Sintáctico

Este proyecto implementa un analizador léxico y sintáctico para el lenguaje **C_1**. Está desarrollado en C++ utilizando **Flex** para el análisis léxico y un **parser descendente recursivo** escrito a mano.

---

<font color="green">1. Determinar en un archivo Readme, en formato Markdown (.md) o LaTeX (.tex) -- con su respectivo PDF, para este último -- , los conjuntos N, Σ y el símbolo inicial S. (0.5 pts.)</font>

##  Gramática Original

### Símbolo Inicial

```
S = programa
```

### Conjunto de No Terminales (N)

```
N = {
  programa,
  declaraciones, declaracion,
  tipo,
  sentencias, sentencia,
  asignacion,
  condicional, sino,
  ciclo_while, ciclo_for,
  expresion, expresion',
  termino, termino',
  factor,
  comparacion,
  lista_params, resto_params
}
```

### Conjunto de Terminales (Σ)

```
Σ = {
  int, float, char, bool,          -- palabras reservadas de tipo
  if, else, while, for,            -- control de flujo
  true, false,                     -- literales booleanos
  return,                          -- retorno
  id,                              -- identificador
  entero,                          -- literal entero
  flotante,                        -- literal flotante
  cadena,                          -- literal de cadena
  '=',                             -- asignación
  '+', '-', '*', '/',              -- operadores aritméticos
  '==', '!=', '<', '>', '<=', '>=' -- operadores relacionales
  '&&', '||', '!',                 -- operadores lógicos
  '(', ')', '{', '}', ';', ','    -- puntuación
  $                                -- fin de entrada (EOF)
}
```
---

<font color="green">Mostrar en el archivo el proceso de eliminación de ambigüedad o justificar, en caso de no ser necesario. (1 pts.).</font>

## Gramática Original (Producciones P)

```
programa         → declaraciones sentencias

declaraciones    → declaracion declaraciones
                 | ε

declaracion      → tipo id ;
                 | tipo id = expresion ;

tipo             → int
                 | float
                 | char
                 | bool

sentencias       → sentencia sentencias
                 | ε

sentencia        → asignacion
                 | condicional
                 | ciclo_while
                 | ciclo_for

asignacion       → id = expresion ;

condicional      → if ( comparacion ) { sentencias } sino

sino             → else { sentencias }
                 | ε

ciclo_while      → while ( comparacion ) { sentencias }

ciclo_for        → for ( asignacion comparacion ; asignacion ) { sentencias }

expresion        → expresion + termino
                 | expresion - termino
                 | termino

termino          → termino * factor
                 | termino / factor
                 | factor

factor           → ( expresion )
                 | id
                 | entero
                 | flotante
                 | true
                 | false

comparacion      → expresion == expresion
                 | expresion != expresion
                 | expresion <  expresion
                 | expresion >  expresion
                 | expresion <= expresion
                 | expresion >= expresion
```

---

## Eliminación de Ambigüedad

### Análisis

La gramática presenta **ambigüedad** en dos puntos:

#### Producción `if-else` 

La construcción `if-else` puede ser ambigua cuando se anidan condicionales, ya que el `else` podría asociarse con cualquier `if` previo.

**Ejemplo ambiguo:**
```c
if (a > b) if (c > d) x = 1; else x = 2;
```

**Resolución:** Se adopta la regla estándar de C: **el `else` siempre se asocia al `if` más cercano**. Esto se garantiza en el parser descendente recursivo porque `sino` se consume inmediatamente después de parsear el bloque del `if` interior antes de regresar al `if` exterior.

No se requiere modificar la gramática; la resolución es **implícita en la implementación recursiva descendente**.

#### Expresiones aritméticas

Las producciones de `expresion` y `termino` son ambiguas en su forma original porque no establecen precedencia ni asociatividad. Se resuelve al eliminar la recursividad izquierda (ver sección 3).

La ambigüedad se resuelve mediante la transformación de la gramática en las siguientes secciones.

---

<font color="green">Mostrar en el archivo el proceso de eliminación de la recursividad izquierda o justificar, en caso de no ser necesario. (1 pts.)</font>

## Eliminación de Recursividad Izquierda

Las producciones `expresion` y `termino` presentan **recursividad izquierda directa**:

```
expresion → expresion + termino   ← recursividad izquierda
          | expresion - termino   ← recursividad izquierda
          | termino

termino   → termino * factor      ← recursividad izquierda
          | termino / factor      ← recursividad izquierda
          | factor
```

### Método de Eliminación

Dada una producción con recursividad izquierda de la forma:

```
A → A α₁ | A α₂ | … | β₁ | β₂ | …
```

Se transforma en:

```
A  → β₁ A' | β₂ A' | …
A' → α₁ A' | α₂ A' | ε
```

### Aplicación a `expresion`

**Antes:**
```
expresion → expresion + termino
          | expresion - termino
          | termino
```

**Después:**
```
expresion  → termino expresion'
expresion' → + termino expresion'
           | - termino expresion'
           | ε
```

### Aplicación a `termino`

**Antes:**
```
termino → termino * factor
        | termino / factor
        | factor
```

**Después:**
```
termino  → factor termino'
termino' → * factor termino'
          | / factor termino'
          | ε
```

---

<font color="green">Mostrar en el archivo el proceso de factorización izquierda o justificar, en caso de no ser necesario. (1 pts.)</font>

## Factorización Izquierda

Se revisan todas las producciones buscando prefijos comunes entre alternativas del mismo no terminal.

#### `declaracion`

```
declaracion → tipo id ;
            | tipo id = expresion ;
```

Ambas alternativas comparten el prefijo `tipo id`. Se factoriza:

```
declaracion  → tipo id declaracion'
declaracion' → ;
             | = expresion ;
```

#### Resto de producciones

| No terminal | ¿Prefijo común? | Acción |
|-------------|-----------------|--------|
| `programa` | No | Sin cambios |
| `declaraciones` | No | Sin cambios |
| `tipo` | No | Sin cambios |
| `sentencias` | No | Sin cambios |
| `sentencia` | No (cada alternativa inicia con terminal distinto: `id`, `if`, `while`, `for`) | Sin cambios |
| `condicional` | No | Sin cambios |
| `sino` | No | Sin cambios |
| `ciclo_while` | No | Sin cambios |
| `ciclo_for` | No | Sin cambios |
| `comparacion` | Sí (todas inician con `expresion`) | Ver abajo |
| `factor` | No | Sin cambios |

#### `comparacion`

```
comparacion → expresion == expresion
            | expresion != expresion
            | expresion <  expresion
            | expresion >  expresion
            | expresion <= expresion
            | expresion >= expresion
```

Todas las alternativas comparten el prefijo `expresion`. Se factoriza:

```
comparacion  → expresion op_rel expresion
op_rel       → ==
             | !=
             | <
             | >
             | <=
             | >=
```

---

<font color="green">Mostrar en el archivo los nuevos conjuntos N y P. (0.5 pts.)</font>

## Gramática Final

### Nuevo Conjunto de No Terminales (N')

```
N' = {
  programa,
  declaraciones, declaracion, declaracion',
  tipo,
  sentencias, sentencia,
  asignacion,
  condicional, sino,
  ciclo_while, ciclo_for,
  expresion, expresion',
  termino, termino',
  factor,
  comparacion, op_rel
}
```

### Nuevas Producciones (P')

```
(1)  programa      → declaraciones sentencias

(2)  declaraciones → declaracion declaraciones
(3)               | ε

(4)  declaracion   → tipo id declaracion'
(5)  declaracion'  → ;
(6)               | = expresion ;

(7)  tipo          → int
(8)               | float
(9)               | char
(10)              | bool

(11) sentencias    → sentencia sentencias
(12)              | ε

(13) sentencia     → asignacion
(14)              | condicional
(15)              | ciclo_while
(16)              | ciclo_for

(17) asignacion    → id = expresion ;

(18) condicional   → if ( comparacion ) { sentencias } sino
(19) sino          → else { sentencias }
(20)              | ε

(21) ciclo_while   → while ( comparacion ) { sentencias }

(22) ciclo_for     → for ( asignacion comparacion ; asignacion ) { sentencias }

(23) expresion     → termino expresion'
(24) expresion'    → + termino expresion'
(25)              | - termino expresion'
(26)              | ε

(27) termino       → factor termino'
(28) termino'      → * factor termino'
(29)              | / factor termino'
(30)              | ε

(31) factor        → ( expresion )
(32)              | id
(33)              | entero
(34)              | flotante
(35)              | true
(36)              | false

(37) comparacion   → expresion op_rel expresion
(38) op_rel        → ==
(39)              | !=
(40)              | <
(41)              | >
(42)              | <=
(43)              | >=
```

---

## Analizador Léxico (`lexer.ll`)

El analizador léxico reconoce los siguientes tokens definidos en `Symbols.hpp`:

### Tokens definidos

| Token | Lexema / Patrón | Descripción |
|-------|-----------------|-------------|
| `t_int` | `int` | Tipo entero |
| `t_float` | `float` | Tipo flotante |
| `t_char` | `char` | Tipo carácter |
| `t_bool` | `bool` | Tipo booleano |
| `t_if` | `if` | Condicional |
| `t_else` | `else` | Alternativa |
| `t_while` | `while` | Ciclo while |
| `t_for` | `for` | Ciclo for |
| `t_true` | `true` | Literal verdadero |
| `t_false` | `false` | Literal falso |
| `t_return` | `return` | Retorno |
| `t_id` | `[a-zA-Z_][a-zA-Z0-9_]*` | Identificador |
| `t_entero` | `[0-9]+` | Literal entero |
| `t_flotante` | `[0-9]+"."[0-9]+` | Literal flotante |
| `t_cadena` | `\"[^\"]*\"` | Literal de cadena |
| `t_igual` | `=` | Asignación |
| `t_igualigual` | `==` | Igualdad |
| `t_diferente` | `!=` | Diferente |
| `t_menor` | `<` | Menor que |
| `t_mayor` | `>` | Mayor que |
| `t_menorigual` | `<=` | Menor o igual |
| `t_mayorigual` | `>=` | Mayor o igual |
| `t_mas` | `+` | Suma |
| `t_menos` | `-` | Resta |
| `t_por` | `*` | Multiplicación |
| `t_div` | `/` | División |
| `t_and` | `&&` | Y lógico |
| `t_or` | `\|\|` | O lógico |
| `t_not` | `!` | Negación lógica |
| `t_parenizq` | `(` | Paréntesis izquierdo |
| `t_parender` | `)` | Paréntesis derecho |
| `t_llaveizq` | `{` | Llave izquierda |
| `t_llaveder` | `}` | Llave derecha |
| `t_puntoycoma` | `;` | Punto y coma |
| `t_coma` | `,` | Coma |
| `t_eof` | `<<EOF>>` | Fin de archivo |

### Definición del `lexer.ll`

```flex
%{
#include <iostream>
#include <string>
using namespace std;

#include "headers/Symbols.hpp"
#include "headers/Lexer.hpp"

int line = 1;
%}

%option c++
%option outfile="Lexer.cpp"
%option yyclass="Lexer"

%%

[ \t\r]+          { /* ignorar espacios y tabulaciones */ }
"\n"              { line++; }

"int"             { return t_int;        }
"float"           { return t_float;      }
"char"            { return t_char;       }
"bool"            { return t_bool;       }
"if"              { return t_if;         }
"else"            { return t_else;       }
"while"           { return t_while;      }
"for"             { return t_for;        }
"true"            { return t_true;       }
"false"           { return t_false;      }
"return"          { return t_return;     }

[a-zA-Z_][a-zA-Z0-9_]*   { return t_id;       }
[0-9]+"."[0-9]+           { return t_flotante; }
[0-9]+                    { return t_entero;   }
\"[^\"]*\"                { return t_cadena;   }

"=="              { return t_igualigual; }
"!="              { return t_diferente;  }
"<="              { return t_menorigual; }
">="              { return t_mayorigual; }
"<"               { return t_menor;      }
">"               { return t_mayor;      }
"="               { return t_igual;      }

"+"               { return t_mas;        }
"-"               { return t_menos;      }
"*"               { return t_por;        }
"/"               { return t_div;        }

"&&"              { return t_and;        }
"||"              { return t_or;         }
"!"               { return t_not;        }

"("               { return t_parenizq;   }
")"               { return t_parender;   }
"{"               { return t_llaveizq;   }
"}"               { return t_llaveder;   }
";"               { return t_puntoycoma; }
","               { return t_coma;       }

<<EOF>>           { return t_eof;        }

.                 { cout << "ERROR LÉXICO: " << yytext
                         << " en la línea " << line << endl; }

%%

int yyFlexLexer::yywrap() {
    return 1;
}

int Lexer::getLine() {
    return line;
}
```

<!-- ### Notas importantes del léxico

- Las **palabras reservadas** se definen **antes** que el patrón de identificador para garantizar prioridad.
- Los **operadores de dos caracteres** (`==`, `!=`, `<=`, `>=`, `&&`, `||`) se definen antes que los de un carácter para evitar conflictos.
- Los **literales flotantes** se definen antes que los enteros para que `3.14` no sea tokenizado como `3` seguido de `.14`.
- Los **comentarios** de una línea pueden agregarse con la regla: `"//"[^\n]*  { /* ignorar */ }` -->

---

## Estructura actualizada del proyecto
 
```
.
├── Makefile          # Reglas de compilación
├── main.cpp          # Punto de entrada
├── lexer.ll          # Definición del analizador léxico (Flex)
├── Lexer.cpp         # Código generado por Flex (no editar)
├── Parser.cpp        # Implementación del parser (descenso recursivo)
├── headers/
│   ├── Symbols.hpp   # Enumeraciones Token y NoTerm (terminales y no terminales)
│   ├── Lexer.hpp     # Declaración de la clase Lexer
│   └── Parser.hpp    # Declaración de la clase Parser
└── pruebas/
    ├── prueba_v1     # Válido — while, if/else, expresiones aritméticas
    ├── prueba_v2     # Válido — for, if anidado, expresión con paréntesis
    ├── prueba_i1     # Inválido — punto y coma faltante (declaración y asignación)
    └── prueba_i2     # Inválido — condición mal formada, bloque sin cerrar
```
 
---
 
## Compilación
 
```bash
# Compilar todo el proyecto (genera Lexer.cpp con Flex si hace falta)
make
 
# Limpiar objetos, ejecutable y Lexer.cpp generado
make clean
 
# Limpiar y recompilar desde cero
make clean && make
```
 
---
 
## Ejecución
 
```bash
# Sintaxis general
./parser <archivo>
 
# Casos válidos — deben imprimir: "La cadena es aceptada"
./parser pruebas/prueba_v1
./parser pruebas/prueba_v2
 
# Casos inválidos — deben imprimir errores de sintaxis con número de línea
./parser pruebas/prueba_i1
./parser pruebas/prueba_i2
```
 
---
 
## Casos de prueba
 
| Archivo | Tipo | Construcciones ejercitadas |
|---|---|---|
| `prueba_v1` | Válido | `while`, `if/else`, declaraciones múltiples, `==`, `*` |
| `prueba_v2` | Válido | `for`, `if` anidado, expresión con `()`, `+`, `*`, `/`, `-` |
| `prueba_i1` | Inválido | `;` faltante en declaración (línea 1) y en asignación (línea 5) |
| `prueba_i2` | Inválido | `if` sin operador relacional (línea 5), bloque `while` sin `}` |
 
### Salida esperada
 
```
# prueba_v1
La cadena es aceptada
 
# prueba_v2
La cadena es aceptada
 
# prueba_i1
ERROR DE SINTAXIS se esperaba ';' al final de la declaracion en la linea 2
ERROR DE SINTAXIS se esperaba ';' al final de la asignacion en la linea 6
La cadena es aceptada
 
# prueba_i2
ERROR DE SINTAXIS se esperaba un operador relacional (==, !=, <, >, <=, >=) en la linea 5
ERROR DE SINTAXIS factor invalido: se esperaba id, numero, true, false o '(' en la linea 5
ERROR DE SINTAXIS se esperaba '}' en while en la linea 11
La cadena es aceptada
```
 
> **Nota:** el parser usa recuperación de errores por modo pánico implícito — tras detectar un error continúa el análisis desde el siguiente token, por lo que puede reportar varios errores en una sola pasada.
 
---
 
## Dependencias
 
| Herramienta | Versión mínima | Uso |
|---|---|---|
| `g++` | 17 | Compilador C++ |
| `flex` | 2.6 | Generador del analizador léxico |
| `libfl-dev` | — | Biblioteca de soporte de Flex (`-lfl`) |
 
Instalación en sistemas Debian/Ubuntu:
 
```bash
sudo apt install g++ flex libfl-dev
```
