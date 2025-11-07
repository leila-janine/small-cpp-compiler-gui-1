#ifndef ASM_EMITTER_H
#define ASM_EMITTER_H

#include <string>
#include <vector>
#include "IR.h"

class AsmEmitter {
public:
    AsmEmitter();
    ~AsmEmitter();

    void emitAdd(const std::string& op1, const std::string& op2, const std::string& result);
    void emitSub(const std::string& op1, const std::string& op2, const std::string& result);
    void emitMul(const std::string& op1, const std::string& op2, const std::string& result);
    void emitDiv(const std::string& op1, const std::string& op2, const std::string& result);
    void emitLoad(const std::string& src, const std::string& dest);
    void emitStore(const std::string& src, const std::string& dest);
    void finalize();

private:
    void emitHeader();
    void emitFooter();
    void emitInstruction(const std::string& instr);
    void writeToFile(const std::string& filename);

    std::string output;
};

#endif // ASM_EMITTER_H