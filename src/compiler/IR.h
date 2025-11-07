#ifndef IR_H
#define IR_H

#include <vector>
#include <string>
#include <sstream>  // <-- ADDED
#include <iomanip> // <-- ADDED

enum class IRNodeType {
    ADD, SUB, MUL, DIV,
    LOAD, STORE, JUMP,
    LABEL, CALL, RETURN
};

inline std::string irNodeTypeToString(IRNodeType type) {
    switch (type) {
        case IRNodeType::ADD:    return "ADD";
        case IRNodeType::SUB:    return "SUB";
        case IRNodeType::MUL:    return "MUL";
        case IRNodeType::DIV:    return "DIV";
        case IRNodeType::LOAD:   return "LOAD";
        case IRNodeType::STORE:  return "STORE";
        case IRNodeType::JUMP:   return "JUMP";
        case IRNodeType::LABEL:  return "LABEL";
        case IRNodeType::CALL:   return "CALL";
        case IRNodeType::RETURN: return "RETURN";
        default:                 return "???";
    }
}

struct IRNode {
    IRNodeType type;
    std::string operand1;
    std::string operand2;
    std::string result;

    IRNode(IRNodeType type, const std::string& op1, const std::string& op2, const std::string& res)
        : type(type), operand1(op1), operand2(op2), result(res) {}

    // --- ADD THIS toString() METHOD ---
    std::string toString() const {
        std::stringstream ss;
        ss << std::left << std::setw(10) << irNodeTypeToString(type);
        
        switch (type) {
            case IRNodeType::LOAD:
                ss << std::setw(15) << result << " = " << operand1;
                break;
            case IRNodeType::STORE:
                ss << std::setw(15) << operand1 << " -> " << result;
                break;
            case IRNodeType::ADD:
            case IRNodeType::SUB:
            case IRNodeType::MUL:
            case IRNodeType::DIV:
                ss << std::setw(15) << result << " = " << operand1 << ", " << operand2;
                break;
            case IRNodeType::LABEL:
                ss << operand1 << ":";
                break;
            case IRNodeType::JUMP:
                ss << "goto " << result;
                break;
            case IRNodeType::CALL:
                ss << std::setw(15) << result << " = call " << operand1;
                break;
            case IRNodeType::RETURN:
                ss << operand1;
                break;
            default:
                ss << operand1 << ", " << operand2 << ", " << result;
        }
        return ss.str();
    }
};

class IR {
public:
    IR() = default;
    void addNode(const IRNode& node) { nodes.push_back(node); }
    void clear() { nodes.clear(); }
    const std::vector<IRNode>& getNodes() const { return nodes; }
    std::vector<IRNode>& getNodes() { return nodes; }

private:
    std::vector<IRNode> nodes;
};

#endif // IR_H