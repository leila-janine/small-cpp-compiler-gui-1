# Simple C++ Compiler with GUI

This project is a simple C++ compiler designed to translate C++ source code into executable machine code. It implements a subset of C++ features, allowing users to write basic programs and execute them on their local machine. The primary goal of this project is to serve as an educational tool for understanding compiler design and the compilation process.

## Features

- **Lexical Analysis**: Tokenization of C++ code to identify keywords, operators, identifiers, and literals.
- **Syntax Analysis**: Parsing the token stream to construct an Abstract Syntax Tree (AST) based on a defined grammar.
- **Semantic Analysis**: Checking for semantic errors, such as type mismatches and variable scope resolution.
- **Intermediate Code Generation**: Translating the AST into an intermediate representation (IR) that is easier to manipulate.
- **Code Optimization**: Basic optimization techniques to improve the efficiency of the generated code.
- **Code Generation**: Producing assembly or machine code from the intermediate representation.
- **Error Handling**: Providing informative error messages for lexical, syntax, and semantic errors.
- **Graphical User Interface (GUI)**: A user-friendly interface for interacting with the compiler.

## Project Structure

```
small-cpp-compiler-gui
├── docs
│   ├── design.md
│   ├── grammar.md
│   └── user-guide.md
├── examples
│   └── hello.cpp
├── grammar
│   ├── lexer.l
│   └── parser.y
├── src
│   ├── main.cpp
│   ├── common.h
│   ├── compiler
│   │   ├── Lexer.cpp
│   │   ├── Lexer.h
│   │   ├── Parser.cpp
│   │   ├── Parser.h
│   │   ├── AST.h
│   │   ├── AST.cpp
│   │   ├── SemanticAnalyzer.h
│   │   ├── SemanticAnalyzer.cpp
│   │   ├── IR.h
│   │   ├── IR.cpp
│   │   ├── Optimizer.h
│   │   ├── Optimizer.cpp
│   │   ├── CodeGen.h
│   │   └── CodeGen.cpp
│   └── utils
│       ├── SymbolTable.h
│       ├── SymbolTable.cpp
│       ├── ErrorReporter.h
│       └── ErrorReporter.cpp
├── gui
│   ├── CMakeLists.txt
│   ├── MainWindow.h
│   ├── MainWindow.cpp
│   ├── resources.qrc
│   └── ui
│       └── MainWindow.ui
├── backend
│   ├── x86_64
│   │   ├── AsmEmitter.h
│   │   └── AsmEmitter.cpp
│   └── wasm
│       ├── WasmEmitter.h
│       └── WasmEmitter.cpp
├── tests
│   ├── lexer_tests.cpp
│   ├── parser_tests.cpp
│   ├── semantic_tests.cpp
│   └── integration_tests.cpp
├── scripts
│   ├── build.sh
│   ├── generate_lexer.sh
│   └── run_example.sh
├── third_party
│   └── README.md
├── CMakeLists.txt
├── Makefile
├── LICENSE
└── README.md
```

## Getting Started

1. **Clone the Repository**: 
   ```
   git clone <repository-url>
   cd small-cpp-compiler-gui
   ```

2. **Build the Project**: 
   Follow the instructions in the `scripts/build.sh` script or use CMake to configure and build the project.

3. **Run the Compiler**: 
   Use the GUI to load a C++ source file and compile it. You can also run example programs provided in the `examples` directory.

## Contributing

Contributions are welcome! Please read the `CONTRIBUTING.md` file for details on our code of conduct, and the process for submitting pull requests.

## License

This project is licensed under the MIT License - see the `LICENSE` file for details.