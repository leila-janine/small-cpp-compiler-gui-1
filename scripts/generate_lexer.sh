#!/bin/bash

# This script generates the lexer from the lexer definition file using Flex.

# Check if the lexer definition file exists
if [ ! -f ../grammar/lexer.l ]; then
    echo "Lexer definition file not found!"
    exit 1
fi

# Generate the lexer
flex -o ../src/compiler/Lexer.cpp ../grammar/lexer.l

# Check if the generation was successful
if [ $? -eq 0 ]; then
    echo "Lexer generated successfully: ../src/compiler/Lexer.cpp"
else
    echo "Failed to generate lexer."
    exit 1
fi