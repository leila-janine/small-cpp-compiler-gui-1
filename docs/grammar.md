# Grammar Rules for Simple C++ Compiler

This document outlines the grammar rules used in the simple C++ compiler. The grammar is defined using BNF (Backus-Naur Form) notation and covers a subset of C++ features to facilitate basic program compilation.

## Lexical Elements

### Keywords
```
if | else | while | return | int | float | void | for | break | continue | class | public | private | protected | this | new | delete
```

### Operators
```
+ | - | * | / | % | = | == | != | < | > | <= | >= | && | || | !
```

### Identifiers
```
<identifier> ::= <letter> <identifier_tail>
<identifier_tail> ::= <letter_or_digit> <identifier_tail> | ε
<letter> ::= [a-zA-Z]
<digit> ::= [0-9]
<letter_or_digit> ::= <letter> | <digit>
```

### Literals
```
<int_literal> ::= <digit> <digit_tail>
<digit_tail> ::= <digit> <digit_tail> | ε
<float_literal> ::= <digit> <digit_tail> '.' <digit> <digit_tail>
<string_literal> ::= '"' <character_sequence> '"'
<character_sequence> ::= <character> <character_sequence> | ε
<character> ::= [^"]
```

## Syntax Rules

### Program Structure
```
<program> ::= <declaration>*
<declaration> ::= <function_declaration> | <class_declaration> | <variable_declaration>
```

### Function Declaration
```
<function_declaration> ::= <type> <identifier> '(' <parameter_list> ')' <block>
<parameter_list> ::= <parameter> (',' <parameter>)*
<parameter> ::= <type> <identifier>
<block> ::= '{' <statement>* '}'
```

### Class Declaration
```
<class_declaration> ::= 'class' <identifier> '{' <class_member>* '}'
<class_member> ::= <variable_declaration> | <function_declaration>
```

### Variable Declaration
```
<variable_declaration> ::= <type> <identifier> ('=' <expression>)? ';'
```

### Statements
```
<statement> ::= <expression_statement> | <compound_statement> | <if_statement> | <while_statement> | <return_statement>
<expression_statement> ::= <expression> ';'
<compound_statement> ::= '{' <statement>* '}'
<if_statement> ::= 'if' '(' <expression> ')' <statement> ('else' <statement>)?
<while_statement> ::= 'while' '(' <expression> ')' <statement>
<return_statement> ::= 'return' <expression>? ';'
```

### Expressions
```
<expression> ::= <logical_or_expression>
<logical_or_expression> ::= <logical_and_expression> ('||' <logical_and_expression>)*
<logical_and_expression> ::= <equality_expression> ('&&' <equality_expression>)*
<equality_expression> ::= <relational_expression> (('==' | '!=') <relational_expression>)*
<relational_expression> ::= <additive_expression> (('<' | '>' | '<=' | '>=') <additive_expression>)*
<additive_expression> ::= <multiplicative_expression> (('+' | '-') <multiplicative_expression>)*
<multiplicative_expression> ::= <primary_expression> (('*' | '/' | '%') <primary_expression>)*
<primary_expression> ::= <identifier> | <int_literal> | <float_literal> | <string_literal> | '(' <expression> ')'
```

## Error Handling

The compiler will provide informative error messages for the following types of errors:
- Lexical errors: Unrecognized tokens or invalid characters.
- Syntax errors: Violations of the defined grammar rules.
- Semantic errors: Issues such as type mismatches or undeclared variables.

This grammar serves as the foundation for the compiler's parsing capabilities and will be expanded as additional features are implemented.