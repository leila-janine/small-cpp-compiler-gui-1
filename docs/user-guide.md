# User Guide for Small C++ Compiler

## Introduction
The Small C++ Compiler is an educational tool designed to help users understand the fundamentals of compiler design and the compilation process. This compiler translates a subset of C++ source code into executable machine code, allowing users to write and execute basic programs on their local machines.

## Features
- **Lexical Analysis**: Tokenizes C++ code to identify keywords, operators, identifiers, and literals.
- **Syntax Analysis**: Parses the token stream to construct an Abstract Syntax Tree (AST) based on defined grammar.
- **Semantic Analysis**: Checks for semantic errors, such as type mismatches and variable scope resolution.
- **Intermediate Code Generation**: Translates the AST into an intermediate representation (IR) for easier manipulation.
- **Code Optimization**: Implements basic optimization techniques to improve the efficiency of the generated code.
- **Code Generation**: Produces assembly or machine code from the intermediate representation.
- **Error Handling**: Provides informative error messages for lexical, syntax, and semantic errors.

## Getting Started
1. **Installation**: Follow the instructions in the `README.md` file to set up the compiler on your local machine.
2. **Building the Project**: Use the provided `build.sh` script or the `Makefile` to compile the project. Ensure you have all necessary dependencies installed.

## Using the Compiler
1. **Writing Code**: Create a C++ source file (e.g., `hello.cpp`) in the `examples` directory. You can use the provided example as a reference.
2. **Compiling Code**: Run the compiler from the command line or through the GUI. The GUI provides an interface to load your C++ file and compile it.
3. **Executing Code**: After successful compilation, execute the generated machine code to see the output of your program.

## GUI Overview
- **Main Window**: The main interface where you can load source files, view compilation results, and see error messages.
- **Error Display**: Any errors encountered during compilation will be displayed in the GUI, helping you identify and fix issues in your code.

## Example
Here is a simple example of a C++ program that can be compiled using the Small C++ Compiler:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, World!" << std::endl;
    return 0;
}
```

Save this code in `examples/hello.cpp` and use the compiler to compile and run it.

## Troubleshooting
- If you encounter errors during compilation, check the error messages displayed in the GUI for guidance on resolving issues.
- Ensure that your code adheres to the supported subset of C++ features.

## Conclusion
The Small C++ Compiler is a valuable tool for learning about compiler design and the compilation process. By experimenting with the compiler, you can gain insights into how programming languages are translated into machine code.