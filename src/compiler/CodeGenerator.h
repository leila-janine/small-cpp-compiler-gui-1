#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include <string>
#include <vector>
#include "IRGenerator.h"

class CodeGenerator {
public:
    enum class Architecture {
        X86_64,
        ARM,
        WASM
    };

    CodeGenerator(Architecture arch = Architecture::X86_64) : targetArch(arch) {}
    
    std::string generateAssembly(const std::vector<IRInstruction>& ir);
    
private:
    Architecture targetArch;
    
    // Helper methods for different architectures
    std::string generateX86Assembly(const std::vector<IRInstruction>& ir);
    std::string generateARMAssembly(const std::vector<IRInstruction>& ir);
    std::string generateWASMCode(const std::vector<IRInstruction>& ir);
};

#endif // CODE_GENERATOR_H