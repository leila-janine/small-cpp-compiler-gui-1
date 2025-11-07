#ifndef IR_H
#define IR_H

#include <vector>
#include <string>

enum class IRNodeType {
    ADD, SUB, MUL, DIV,
    LOAD, STORE, JUMP,
    LABEL, CALL, RETURN
};

struct IRNode {
    IRNodeType type;
    std::string operand1;
    std::string operand2;
    std::string result;

    IRNode(IRNodeType type, const std::string& op1, const std::string& op2, const std::string& res)
        : type(type), operand1(op1), operand2(op2), result(res) {}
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
