#include "AsmEmitter.h"
#include <fstream>
#include <sstream>
#include <iostream> 

AsmEmitter::AsmEmitter() {
    output.clear();
    emitHeader();
}

AsmEmitter::~AsmEmitter() {}

void AsmEmitter::emitHeader() {
    output += ".section .text\n";
    output += ".global main\n";
    output += "main:\n";
    output += "    push %rbp\n";
    output += "    mov %rsp, %rbp\n";
}

void AsmEmitter::emitFooter() {
    output += "    mov %rbp, %rsp\n";
    output += "    pop %rbp\n";
    output += "    ret\n";
}

void AsmEmitter::emitInstruction(const std::string& instr) {
    output += "    " + instr + "\n";
}

void AsmEmitter::emitAdd(const std::string& op1, const std::string& op2, const std::string& result) {
    emitInstruction("mov " + op1 + ", %rax");
    emitInstruction("add " + op2 + ", %rax");
    emitInstruction("mov %rax, " + result);
}

void AsmEmitter::emitSub(const std::string& op1, const std::string& op2, const std::string& result) {
    emitInstruction("mov " + op1 + ", %rax");
    emitInstruction("sub " + op2 + ", %rax");
    emitInstruction("mov %rax, " + result);
}

void AsmEmitter::emitMul(const std::string& op1, const std::string& op2, const std::string& result) {
    emitInstruction("mov " + op1 + ", %rax");
    emitInstruction("imul " + op2);
    emitInstruction("mov %rax, " + result);
}

void AsmEmitter::emitDiv(const std::string& op1, const std::string& op2, const std::string& result) {
    emitInstruction("mov " + op1 + ", %rax");
    emitInstruction("cqo");
    emitInstruction("idiv " + op2);
    emitInstruction("mov %rax, " + result);
}

void AsmEmitter::emitLoad(const std::string& src, const std::string& dest) {
    emitInstruction("mov " + src + ", " + dest);
}

void AsmEmitter::emitStore(const std::string& src, const std::string& dest) {
    emitInstruction("mov " + src + ", " + dest);
}

// --- THIS IS THE FIXED FUNCTION ---
void AsmEmitter::finalize(const std::string& outputFile) {
    emitFooter();
    // It now writes to the correct file path instead of "output.asm"
    writeToFile(outputFile); 
}
// --- END OF FIX ---

void AsmEmitter::writeToFile(const std::string& filename) {
    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        outFile << output;
        outFile.close();
    } else {
        std::cerr << "Error: Could not open assembly output file: " << filename << std::endl;
        std::cerr.flush(); // <-- Added flush here too
    }
}