#ifndef WASM_EMITTER_H
#define WASM_EMITTER_H

#include <string>
#include <vector>
#include "IR.h"

class WasmEmitter {
public:
    WasmEmitter();
    ~WasmEmitter();

    void emit(const std::vector<IRInstruction>& instructions, const std::string& outputFile);

private:
    void emitHeader();
    void emitFunction(const IRFunction& function);
    void emitInstruction(const IRInstruction& instruction);
    void emitFooter();

    std::string output;
};

#endif // WASM_EMITTER_H