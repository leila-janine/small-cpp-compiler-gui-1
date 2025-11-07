#include "WasmEmitter.h"
#include "IR.h"
#include <iostream>
#include <string>

WasmEmitter::WasmEmitter() {
    // Initialize the WebAssembly module
}

void WasmEmitter::emit(const IR& ir) {
    // Translate the Intermediate Representation (IR) into WebAssembly code
    for (const auto& instruction : ir.getInstructions()) {
        emitInstruction(instruction);
    }
}

void WasmEmitter::emitInstruction(const IRInstruction& instruction) {
    // Handle different types of IR instructions and convert them to WebAssembly
    switch (instruction.getType()) {
        case IRInstructionType::ADD:
            std::cout << "  (i32.add)\n"; // Example for addition
            break;
        case IRInstructionType::SUB:
            std::cout << "  (i32.sub)\n"; // Example for subtraction
            break;
        // Add cases for other instruction types
        default:
            std::cerr << "Error: Unsupported instruction type\n";
            break;
    }
}

std::string WasmEmitter::getModule() const {
    // Return the generated WebAssembly module as a string
    return "(module\n" + moduleContent + "\n)";
}