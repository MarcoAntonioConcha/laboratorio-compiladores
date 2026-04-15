#include "headers/Parser.hpp"
#include <iostream>

namespace C_1
{
  Parser::Parser(/* args */)
  {
  }

  Parser::Parser(Lexer *lexer)
  {
    this->lexer = lexer;
  }

  Parser::~Parser()
  {
  }

  /************************************************************************/
  /**                                                                    **/
  /**                        Utilidades internas                         **/
  /**                                                                    **/
  /************************************************************************/

  /**
   * eat()
   * Consume el token actual solicitando el siguiente al lexer.
   * Retorna el token recién consumido.
   */
  Token Parser::eat()
  {
    return (Token)lexer->yylex();
  }

  /**
   * error()
   * Imprime un mensaje de error sintáctico indicando la línea donde ocurrió.
   */
  void Parser::error(string msg)
  {
    cout << "ERROR DE SINTAXIS " << msg
         << " en la linea " << lexer->getLine() << endl;
  }

  /**
   * parse()
   * Punto de entrada del análisis. Obtiene el primer token e inicia
   * el reconocimiento desde el símbolo inicial 'programa'.
   */
  void Parser::parse()
  {
    token = eat();
    programa();
    if (token == t_eof)
      cout << "La cadena es aceptada" << endl;
    else
      cout << "La cadena no pertenece al lenguaje generado por la gramatica" << endl;
  }

  /************************************************************************/
  /**                                                                    **/
  /**                       Funciones por cada NT                        **/
  /**                                                                    **/
  /************************************************************************/

  /**
   * programa()
   * Símbolo inicial de la gramática.
   *
   * Producción:
   *   programa → declaraciones sentencias
   */
  void Parser::programa()
  {
    declaraciones();
    sentencias();
  }

  /**
   * declaraciones()
   * Reconoce cero o más declaraciones de variables.
   *
   * Producciones:
   *   declaraciones → declaracion declaraciones
   *                 | ε
   *
   * FIRST(declaracion) = { int, float, char, bool }
   */
  void Parser::declaraciones()
  {
    if (token == t_int   ||
        token == t_float ||
        token == t_char  ||
        token == t_bool)
    {
      declaracion();
      declaraciones();
    }
    // ε : no hacer nada
  }

  /**
   * declaracion()
   * Reconoce una declaración de una o más variables del mismo tipo.
   *
   * Producciones (con lista de ids separados por coma):
   *   declaracion → tipo id lista_ids ;
   *
   * Ejemplo válido: int a, _b;
   */
  void Parser::declaracion()
  {
    tipo();

    if (token == t_id)
      token = eat();
    else
      error("se esperaba un identificador en declaracion");

    lista_ids();

    if (token == t_puntoycoma)
      token = eat();
    else
      error("se esperaba ';' al final de la declaracion");
  }

  /**
   * lista_ids()
   * Reconoce cero o más identificadores adicionales separados por coma
   * dentro de una declaración.
   *
   * Producciones:
   *   lista_ids → , id lista_ids
   *             | ε
   */
  void Parser::lista_ids()
  {
    if (token == t_coma)
    {
      token = eat(); // consume ','
      if (token == t_id)
        token = eat();
      else
        error("se esperaba un identificador despues de ','");
      lista_ids();
    }
    // ε : no hacer nada
  }

  /**
   * tipo()
   * Reconoce un tipo primitivo del lenguaje.
   *
   * Producciones:
   *   tipo → int | float | char | bool
   */
  void Parser::tipo()
  {
    if (token == t_int   ||
        token == t_float ||
        token == t_char  ||
        token == t_bool)
    {
      token = eat();
    }
    else
    {
      error("se esperaba un tipo (int, float, char, bool)");
    }
  }

  /**
   * sentencias()
   * Reconoce cero o más sentencias.
   *
   * Producciones:
   *   sentencias → sentencia sentencias
   *              | ε
   *
   * FIRST(sentencia) = { id, if, while, for }
   */
  void Parser::sentencias()
  {
    if (token == t_id    ||
        token == t_if    ||
        token == t_while ||
        token == t_for)
    {
      sentencia();
      sentencias();
    }
    // ε : no hacer nada
  }

  /**
   * sentencia()
   * Reconoce una sentencia individual.
   *
   * Producciones:
   *   sentencia → asignacion
   *             | condicional
   *             | ciclo_while
   *             | ciclo_for
   */
  void Parser::sentencia()
  {
    if (token == t_id)
      asignacion();
    else if (token == t_if)
      condicional();
    else if (token == t_while)
      ciclo_while();
    else if (token == t_for)
      ciclo_for();
    else
      error("sentencia invalida");
  }

  /**
   * asignacion()
   * Reconoce una sentencia de asignación.
   *
   * Producción:
   *   asignacion → id = expresion ;
   */
  void Parser::asignacion()
  {
    if (token == t_id)
      token = eat();
    else
      error("se esperaba un identificador en asignacion");

    if (token == t_igual)
      token = eat();
    else
      error("se esperaba '=' en asignacion");

    expresion();

    if (token == t_puntoycoma)
      token = eat();
    else
      error("se esperaba ';' al final de la asignacion");
  }

  /**
   * condicional()
   * Reconoce una sentencia if-else.
   *
   * Producción:
   *   condicional → if ( comparacion ) { sentencias } sino
   */
  void Parser::condicional()
  {
    if (token == t_if)
      token = eat();
    else
      error("se esperaba 'if'");

    if (token == t_parenizq)
      token = eat();
    else
      error("se esperaba '(' despues de 'if'");

    comparacion();

    if (token == t_parender)
      token = eat();
    else
      error("se esperaba ')' despues de la condicion");

    if (token == t_llaveizq)
      token = eat();
    else
      error("se esperaba '{' en condicional");

    sentencias();

    if (token == t_llaveder)
      token = eat();
    else
      error("se esperaba '}' en condicional");

    sino();
  }

  /**
   * sino()
   * Reconoce la parte opcional else de un condicional.
   *
   * Producciones:
   *   sino → else { sentencias }
   *         | ε
   */
  void Parser::sino()
  {
    if (token == t_else)
    {
      token = eat();

      if (token == t_llaveizq)
        token = eat();
      else
        error("se esperaba '{' despues de 'else'");

      sentencias();

      if (token == t_llaveder)
        token = eat();
      else
        error("se esperaba '}' al cerrar 'else'");
    }
    // ε : no hacer nada
  }

  /**
   * ciclo_while()
   * Reconoce un ciclo while.
   *
   * Producción:
   *   ciclo_while → while ( comparacion ) { sentencias }
   */
  void Parser::ciclo_while()
  {
    if (token == t_while)
      token = eat();
    else
      error("se esperaba 'while'");

    if (token == t_parenizq)
      token = eat();
    else
      error("se esperaba '(' despues de 'while'");

    comparacion();

    if (token == t_parender)
      token = eat();
    else
      error("se esperaba ')' en while");

    if (token == t_llaveizq)
      token = eat();
    else
      error("se esperaba '{' en while");

    sentencias();

    if (token == t_llaveder)
      token = eat();
    else
      error("se esperaba '}' en while");
  }

  /**
   * ciclo_for()
   * Reconoce un ciclo for.
   *
   * Producción:
   *   ciclo_for → for ( asignacion comparacion ; asignacion ) { sentencias }
   */
  void Parser::ciclo_for()
  {
    if (token == t_for)
      token = eat();
    else
      error("se esperaba 'for'");

    if (token == t_parenizq)
      token = eat();
    else
      error("se esperaba '(' despues de 'for'");

    asignacion();      // inicialización  (ya consume su ';')
    comparacion();     // condición

    if (token == t_puntoycoma)
      token = eat();
    else
      error("se esperaba ';' despues de la condicion en 'for'");

    asignacion();      // actualización   (ya consume su ';')

    if (token == t_parender)
      token = eat();
    else
      error("se esperaba ')' al cerrar 'for'");

    if (token == t_llaveizq)
      token = eat();
    else
      error("se esperaba '{' en for");

    sentencias();

    if (token == t_llaveder)
      token = eat();
    else
      error("se esperaba '}' en for");
  }

  /**
   * expresion()
   * Reconoce una expresión aritmética con suma y resta.
   * Recursividad izquierda eliminada mediante expresion'.
   *
   * Producciones:
   *   expresion  → termino expresion'
   *   expresion' → + termino expresion'
   *              | - termino expresion'
   *              | ε
   */
  void Parser::expresion()
  {
    termino();
    expresion_prima();
  }

  /**
   * expresion_prima()
   * Cola de la expresión (parte recursiva eliminada).
   *
   * Producciones:
   *   expresion' → + termino expresion'
   *              | - termino expresion'
   *              | ε
   */
  void Parser::expresion_prima()
  {
    if (token == t_mas || token == t_menos)
    {
      token = eat();
      termino();
      expresion_prima();
    }
    // ε : no hacer nada
  }

  /**
   * termino()
   * Reconoce un término aritmético con multiplicación y división.
   * Recursividad izquierda eliminada mediante termino'.
   *
   * Producciones:
   *   termino  → factor termino'
   *   termino' → * factor termino'
   *            | / factor termino'
   *            | ε
   */
  void Parser::termino()
  {
    factor();
    termino_prima();
  }

  /**
   * termino_prima()
   * Cola del término (parte recursiva eliminada).
   *
   * Producciones:
   *   termino' → * factor termino'
   *            | / factor termino'
   *            | ε
   */
  void Parser::termino_prima()
  {
    if (token == t_por || token == t_div)
    {
      token = eat();
      factor();
      termino_prima();
    }
    // ε : no hacer nada
  }

  /**
   * factor()
   * Reconoce un factor: literal, identificador o expresión entre paréntesis.
   *
   * Producciones:
   *   factor → ( expresion )
   *           | id
   *           | entero
   *           | flotante
   *           | true
   *           | false
   */
  void Parser::factor()
  {
    if (token == t_parenizq)
    {
      token = eat();
      expresion();
      if (token == t_parender)
        token = eat();
      else
        error("se esperaba ')' en factor");
    }
    else if (token == t_id      ||
             token == t_entero  ||
             token == t_flotante||
             token == t_true    ||
             token == t_false)
    {
      token = eat();
    }
    else
    {
      error("factor invalido: se esperaba id, numero, true, false o '('");
    }
  }

  /**
   * comparacion()
   * Reconoce una expresión de comparación relacional.
   * Factorización izquierda aplicada extrayendo op_rel.
   *
   * Producciones:
   *   comparacion → expresion op_rel expresion
   *   op_rel      → == | != | < | > | <= | >=
   */
  void Parser::comparacion()
  {
    expresion();
    op_rel();
    expresion();
  }

  /**
   * op_rel()
   * Reconoce un operador relacional.
   *
   * Producciones:
   *   op_rel → == | != | < | > | <= | >=
   */
  void Parser::op_rel()
  {
    if (token == t_igualigual ||
        token == t_diferente  ||
        token == t_menor      ||
        token == t_mayor      ||
        token == t_menorigual ||
        token == t_mayorigual)
    {
      token = eat();
    }
    else
    {
      error("se esperaba un operador relacional (==, !=, <, >, <=, >=)");
    }
  }

} // namespace C_1