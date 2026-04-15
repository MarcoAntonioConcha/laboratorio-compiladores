%{
#include <iostream>
#include <string>
using namespace std;

#include "headers/Symbols.hpp"
#include "headers/Lexer.hpp"

int line=1;
%}

%option c++
%option outfile="Lexer.cpp"
%option yyclass="Lexer"

%%

[ \t\r]+                  { /* ignorar espacios y tabulaciones */ }
"\n"                      { line++; }

"int"                     { return t_int;        }
"float"                   { return t_float;      }
"char"                    { return t_char;       }
"bool"                    { return t_bool;       }
"if"                      { return t_if;         }
"else"                    { return t_else;       }
"while"                   { return t_while;      }
"for"                     { return t_for;        }
"true"                    { return t_true;       }
"false"                   { return t_false;      }
"return"                  { return t_return;     }

[a-zA-Z_][a-zA-Z0-9_]*   { return t_id;         }
[0-9]+"."[0-9]+           { return t_flotante;   }
[0-9]+                    { return t_entero;     }
\"[^\"]*\"                { return t_cadena;     }

"=="                      { return t_igualigual; }
"!="                      { return t_diferente;  }
"<="                      { return t_menorigual; }
">="                      { return t_mayorigual; }
"<"                       { return t_menor;      }
">"                       { return t_mayor;      }
"="                       { return t_igual;      }

"+"                       { return t_mas;        }
"-"                       { return t_menos;      }
"*"                       { return t_por;        }
"/"                       { return t_div;        }

"&&"                      { return t_and;        }
"||"                      { return t_or;         }
"!"                       { return t_not;        }

"("                       { return t_parenizq;   }
")"                       { return t_parender;   }
"{"                       { return t_llaveizq;   }
"}"                       { return t_llaveder;   }
";"                       { return t_puntoycoma; }
","                       { return t_coma;       }

"//"[^\n]*                { /* ignorar comentarios de una línea */ }

<<EOF>>                   { return t_eof;        }

.                         { cout << "ERROR LEXICO " << yytext
                                 << " en la linea " << line << endl; }

%%

int yyFlexLexer::yywrap(){
    return 1;
}

int Lexer::getLine()
{
    return line;
}
