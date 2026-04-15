#ifndef __SYMBOLS_HPP__
#define __SYMBOLS_HPP__

/**
 * 1. Gramática G = (N, T, P, S)
 *
 * S = programa
 *
 * N = { programa, declaraciones, declaracion, lista_ids, tipo,
 *       sentencias, sentencia, asignacion, condicional, sino,
 *       ciclo_while, ciclo_for,
 *       expresion, expresion', termino, termino', factor,
 *       comparacion, op_rel }
 *
 * T = { int, float, char, bool, if, else, while, for, true, false,
 *       return, id, entero, flotante, cadena,
 *       ==, !=, <=, >=, <, >, =,
 *       +, -, *, /,
 *       &&, ||, !,
 *       (, ), {, }, ;, ,,
 *       $  (EOF) }
 *
 * P:
 *   programa       → declaraciones sentencias
 *
 *   declaraciones  → declaracion declaraciones | ε
 *   declaracion    → tipo id lista_ids ;
 *   lista_ids      → , id lista_ids | ε
 *   tipo           → int | float | char | bool
 *
 *   sentencias     → sentencia sentencias | ε
 *   sentencia      → asignacion | condicional | ciclo_while | ciclo_for
 *   asignacion     → id = expresion ;
 *   condicional    → if ( comparacion ) { sentencias } sino
 *   sino           → else { sentencias } | ε
 *   ciclo_while    → while ( comparacion ) { sentencias }
 *   ciclo_for      → for ( asignacion comparacion ; asignacion ) { sentencias }
 *
 *   expresion      → termino expresion'
 *   expresion'     → + termino expresion' | - termino expresion' | ε
 *   termino        → factor termino'
 *   termino'       → * factor termino' | / factor termino' | ε
 *   factor         → ( expresion ) | id | entero | flotante | true | false
 *
 *   comparacion    → expresion op_rel expresion
 *   op_rel         → == | != | < | > | <= | >=
 */

/**
 * 2. Conjunto T — tokens del lenguaje
 */
enum Token
{
    primero,        // centinela: valor 0, nunca retornado por el lexer

    // --- EOF ---
    t_eof,          // fin de entrada  $

    // --- Palabras reservadas ---
    t_int,          // int
    t_float,        // float
    t_char,         // char
    t_bool,         // bool
    t_if,           // if
    t_else,         // else
    t_while,        // while
    t_for,          // for
    t_true,         // true
    t_false,        // false
    t_return,       // return

    // --- Identificadores y literales ---
    t_id,           // [a-zA-Z_][a-zA-Z0-9_]*
    t_entero,       // [0-9]+
    t_flotante,     // [0-9]+.[0-9]+
    t_cadena,       // "..."

    // --- Operadores relacionales ---
    t_igualigual,   // ==
    t_diferente,    // !=
    t_menorigual,   // <=
    t_mayorigual,   // >=
    t_menor,        // <
    t_mayor,        // >

    // --- Operador de asignación ---
    t_igual,        // =

    // --- Operadores aritméticos ---
    t_mas,          // +
    t_menos,        // -
    t_por,          // *
    t_div,          // /

    // --- Operadores lógicos ---
    t_and,          // &&
    t_or,           // ||
    t_not,          // !

    // --- Delimitadores ---
    t_parenizq,     // (
    t_parender,     // )
    t_llaveizq,     // {
    t_llaveder,     // }
    t_puntoycoma,   // ;
    t_coma          // ,
};

/**
 * 3. Conjunto N — no terminales de la gramática
 */
enum NoTerm
{
    strEmpty,           // centinela
    nt_programa,
    nt_declaraciones,
    nt_declaracion,
    nt_lista_ids,
    nt_tipo,
    nt_sentencias,
    nt_sentencia,
    nt_asignacion,
    nt_condicional,
    nt_sino,
    nt_ciclo_while,
    nt_ciclo_for,
    nt_expresion,
    nt_expresion_prima,
    nt_termino,
    nt_termino_prima,
    nt_factor,
    nt_comparacion,
    nt_op_rel
};

#endif // !__SYMBOLS_HPP__