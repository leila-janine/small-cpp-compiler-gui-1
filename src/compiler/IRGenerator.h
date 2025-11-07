#ifndef IR_GENERATOR_H
#define IR_GENERATOR_H

#include <string>
#include <vector>
#include "AST.h"

// Three-address code instruction types
enum class IROpType {
    ASSIGN,     // x = y
    ADD,        // x = y + z
    SUB,        // x = y - z
    MUL,        // x = y * z
    DIV,        // x = y / z
    LABEL,      // L1:
    JUMP,       // goto L1
    COND_JUMP,  // if x goto L1
    INPUT,      // read x
    OUTPUT,     // write x
    RETURN      // return x
};

// Three-address code instruction
struct IRInstruction {
    IROpType op;
    std::string result;
    std::string arg1;
    std::string arg2;
    
    IRInstruction(IROpType o, std::string r = "", std::string a1 = "", std::string a2 = "")
        : op(o), result(r), arg1(a1), arg2(a2) {}
};

class IRGenerator {
private:
    std::vector<IRInstruction> instructions;
    int tempCounter;
    int labelCounter;

public:
    IRGenerator() : tempCounter(0), labelCounter(0) {}

    std::string newTemp() {
        return "t" + std::to_string(++tempCounter);
    }

    std::string newLabel() {
        return "L" + std::to_string(++labelCounter);
    }

    void addInstruction(IROpType op, std::string result = "", 
                       std::string arg1 = "", std::string arg2 = "") {
        instructions.push_back(IRInstruction(op, result, arg1, arg2));
    }

    const std::vector<IRInstruction>& getInstructions() const {
        return instructions;
    }

    void generateIR(ASTNode* node);
};

#endif // IR_GENERATOR_H