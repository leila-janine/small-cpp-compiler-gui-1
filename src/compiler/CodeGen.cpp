#include "CodeGen.h"
#include "IR.h"
#include "AsmEmitter.h"
#include <iostream>
#include <vector>

CodeGen::CodeGen() : asmEmitter(new AsmEmitter()) {}

CodeGen::~CodeGen() {
    delete asmEmitter;
}

void CodeGen::generateCode(const IR& ir, const std::string& outputFile) {
    currentOutputFile = outputFile;
    for (const auto& node : ir.getNodes()) {
        generateInstruction(node);
    }
    finalize();
}

void CodeGen::generateInstruction(const IRNode& node) {
    switch (node.type) {
        case IRNodeType::ADD:
            asmEmitter->emitAdd(node.operand1, node.operand2, node.result);
            break;
        case IRNodeType::SUB:
            asmEmitter->emitSub(node.operand1, node.operand2, node.result);
            break;
        case IRNodeType::MUL:
            asmEmitter->emitMul(node.operand1, node.operand2, node.result);
            break;
        case IRNodeType::DIV:
            asmEmitter->emitDiv(node.operand1, node.operand2, node.result);
            break;
        case IRNodeType::LOAD:
            asmEmitter->emitLoad(node.operand1, node.result);
            break;
        case IRNodeType::STORE:
            asmEmitter->emitStore(node.operand1, node.result);
            break;
        default:
            std::cerr << "Error: Unknown IR node type." << std::endl;
            break;
    }
}

// --- THIS IS THE FIXED FUNCTION ---
void CodeGen::finalize() {
    // Pass the correct file path to the emitter
    asmEmitter->finalize(currentOutputFile);
}