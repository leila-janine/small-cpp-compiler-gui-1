%{
#include <stdio.h>
#include <stdlib.h>

void yyerror(const char *s);
int yylex(void);
%}

%union {
    int int_val;
    char* str;
}

%token INT CIN COUT
%token <str> IDENTIFIER
%token <int_val> INTEGER_LITERAL
%token PLUS ASSIGN INPUT_OP OUTPUT_OP SEMICOLON

%type <int_val> expression

%start program

%%

program          : statement_list                              { printf("Program parsed successfully!\n"); }
                ;
statement_list   : statement_list statement                    { printf("Found a statement\n"); }
                | statement                                    { printf("Found first statement\n"); }
                ;
statement        : declaration                                 { printf("Found a declaration\n"); }
                | input_statement                             { printf("Found an input statement\n"); }
                | output_statement                            { printf("Found an output statement\n"); }
                | expression SEMICOLON                        { printf("Found an expression\n"); }
                ;
declaration      : INT IDENTIFIER SEMICOLON                    { printf("Declared variable: %s\n", $2); }
                | INT IDENTIFIER ASSIGN expression SEMICOLON   { printf("Initialized variable %s with value: %d\n", $2, $4); }
                ;
input_statement  : CIN INPUT_OP IDENTIFIER SEMICOLON          { printf("Reading input into variable: %s\n", $3); }
                ;
output_statement : COUT OUTPUT_OP expression SEMICOLON         { printf("Outputting value: %d\n", $3); }
                ;
expression       : expression PLUS INTEGER_LITERAL             { $$ = $1 + $3; printf("Adding %d to get %d\n", $3, $$); }
                | INTEGER_LITERAL                             { $$ = $1; printf("Found number: %d\n", $$); }
                | IDENTIFIER                                  { $$ = 0; printf("Using variable: %s\n", $1); }
                ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main(void) {
    yyparse();
    return 0;
}