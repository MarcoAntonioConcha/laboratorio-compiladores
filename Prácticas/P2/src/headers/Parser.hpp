#ifndef PARSER_H
#define PARSER_H
#include <string>
#include "Lexer.hpp"
#include "Symbols.hpp"
using namespace std;

namespace C_1
{
  class Parser
  {

  private:
    Lexer *lexer;
    int token;

  public:
    Parser();
    Parser(Lexer *lexer);
    ~Parser();

    // ── Símbolo inicial ──────────────────────────────────────────────────
    void programa();

    // ── Declaraciones ────────────────────────────────────────────────────
    void declaraciones();   // declaraciones → declaracion declaraciones | ε
    void declaracion();     // declaracion   → tipo id lista_ids ;
    void lista_ids();       // lista_ids     → , id lista_ids | ε
    void tipo();            // tipo          → int | float | char | bool

    // ── Sentencias ───────────────────────────────────────────────────────
    void sentencias();      // sentencias  → sentencia sentencias | ε
    void sentencia();       // sentencia   → asignacion | condicional | ciclo_while | ciclo_for
    void asignacion();      // asignacion  → id = expresion ;
    void condicional();     // condicional → if ( comparacion ) { sentencias } sino
    void sino();            // sino        → else { sentencias } | ε
    void ciclo_while();     // ciclo_while → while ( comparacion ) { sentencias }
    void ciclo_for();       // ciclo_for   → for ( asignacion comparacion ; asignacion ) { sentencias }

    // ── Expresiones (recursividad izquierda eliminada) ───────────────────
    void expresion();       // expresion  → termino expresion'
    void expresion_prima(); // expresion' → + termino expresion' | - termino expresion' | ε
    void termino();         // termino    → factor termino'
    void termino_prima();   // termino'   → * factor termino' | / factor termino' | ε
    void factor();          // factor     → ( expresion ) | id | entero | flotante | true | false

    // ── Comparaciones (factorización izquierda aplicada) ─────────────────
    void comparacion();     // comparacion → expresion op_rel expresion
    void op_rel();          // op_rel      → == | != | < | > | <= | >=

    // ── Utilidades ───────────────────────────────────────────────────────
    Token eat();
    void  error(string msg);
    void  parse();
  };

} // namespace C_1

#endif