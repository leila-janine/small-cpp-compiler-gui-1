#include "Optimizer.h"
#include <algorithm>

Optimizer::Optimizer() {}

Optimizer::~Optimizer() {}

void Optimizer::optimize(IR& ir) {
    constantFolding(ir);
    deadCodeElimination(ir);
    loopOptimization(ir);
    inlineFunctions(ir);
}

void Optimizer::constantFolding(IR& ir) {
    std::vector<IRNode>& nodes = ir.getNodes();
    for (auto it = nodes.begin(); it != nodes.end(); ++it) {
        if (it->type == IRNodeType::ADD || 
            it->type == IRNodeType::SUB || 
            it->type == IRNodeType::MUL || 
            it->type == IRNodeType::DIV) {
            try {
                int op1 = std::stoi(it->operand1);
                int op2 = std::stoi(it->operand2);
                int result;
                
                switch (it->type) {
                    case IRNodeType::ADD:
                        result = op1 + op2;
                        break;
                    case IRNodeType::SUB:
                        result = op1 - op2;
                        break;
                    case IRNodeType::MUL:
                        result = op1 * op2;
                        break;
                    case IRNodeType::DIV:
                        if (op2 != 0) {
                            result = op1 / op2;
                        } else {
                            continue;
                        }
                        break;
                    default:
                        continue;
                }
                
                *it = IRNode(IRNodeType::LOAD, std::to_string(result), "", it->result);
            } catch (...) {
                continue;
            }
        }
    }
}

void Optimizer::deadCodeElimination(IR& ir) {
    std::vector<IRNode>& nodes = ir.getNodes();
    std::vector<bool> used(nodes.size(), false);
    
    for (const auto& node : nodes) {
        if (node.type == IRNodeType::LOAD) {
            used[std::stoi(node.result)] = true;
        }
    }
    
    auto newEnd = std::remove_if(nodes.begin(), nodes.end(),
        [&](const IRNode& node) {
            return node.type == IRNodeType::STORE && !used[std::stoi(node.result)];
        });
    nodes.erase(newEnd, nodes.end());
}

void Optimizer::loopOptimization(IR& ir) {}

void Optimizer::inlineFunctions(IR& ir) {}
