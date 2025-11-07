%{
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern YYSTYPE yylval;
%}

%option noyywrap

%%

"int"          { return INT; }
"cin"          { return CIN; }
"cout"         { return COUT; }

"+"            { return PLUS; }
"="            { return ASSIGN; }
">>"           { return INPUT_OP; }
"<<"           { return OUTPUT_OP; }
";"            { return SEMICOLON; }

[a-zA-Z_][a-zA-Z0-9_]* { yylval.str = strdup(yytext); return IDENTIFIER; }
[0-9]          { yylval.int_val = atoi(yytext); return INTEGER_LITERAL; }

[ \t\n]+       /* ignore whitespace */
"//".*         /* ignore single-line comments */

.              { printf("Unexpected character: %s\n", yytext); }

%%