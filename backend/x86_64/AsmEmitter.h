#ifndef ASMEMITTER_H
#define ASMEMITTER_H

#include <string>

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
    
    // This function signature is CHANGED
    void finalize(const std::string& outputFile);

private:
    void emitHeader();
    void emitFooter();
    void emitInstruction(const std::string& instr);
    void writeToFile(const std::string& filename);

    std::string output;
};

#endif // ASMEMITTER_H