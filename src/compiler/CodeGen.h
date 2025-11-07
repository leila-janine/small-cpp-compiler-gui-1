#ifndef CODEGEN_H
#define CODEGEN_H

#include "IR.h"
#include <string>

class AsmEmitter;
class IRNode;

class CodeGen {
public:
    CodeGen();
    ~CodeGen();

    void generateCode(const IR& ir, const std::string& outputFile);

private:
    void generateInstruction(const IRNode& node);
    void finalize();
    
    std::string currentOutputFile; // <-- Removed duplicate
    AsmEmitter* asmEmitter;
};

#endif // CODEGEN_H