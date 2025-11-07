#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

// AST Node types
enum class ASTNodeType {
    PROGRAM,
    FUNCTION_DECL,
    VAR_DECL,
    BLOCK,
    BINARY_OP,
    UNARY_OP,
    LITERAL,
    IDENTIFIER
};

// Base class for all AST nodes
class ASTNode {
public:
    ASTNode() = default;
    virtual ~ASTNode() = default;
    // Prevent slicing
    ASTNode(const ASTNode&) = delete;
    ASTNode& operator=(const ASTNode&) = delete;
    
    ASTNodeType type;
    std::vector<std::unique_ptr<ASTNode>> children;
};

// Class for representing integer literals
class IntLiteral : public ASTNode {
public:
    IntLiteral(int value) : value(value) {}
    virtual ~IntLiteral() = default;
    int getValue() const { return value; }

private:
    int value;
};

// Class for representing variable identifiers
class Identifier : public ASTNode {
public:
    Identifier(const std::string &name) : name(name) {}
    virtual ~Identifier() = default;
    const std::string &getName() const { return name; }

private:
    std::string name;
};

// Class for representing binary operations
class BinaryOperation : public ASTNode {
public:
    BinaryOperation(ASTNode *left, const std::string &op, ASTNode *right)
        : left(left), op(op), right(right) {}
    virtual ~BinaryOperation();
    
    ASTNode *getLeft() const { return left; }
    const std::string &getOperator() const { return op; }
    ASTNode *getRight() const { return right; }

private:
    ASTNode *left;
    std::string op;
    ASTNode *right;
};

// Class for representing function declarations
class FunctionDeclaration : public ASTNode {
public:
    FunctionDeclaration(const std::string &name, const std::vector<ASTNode*> &params, ASTNode *body)
        : name(name), params(params), body(body) {}
    virtual ~FunctionDeclaration();
    
    const std::string &getName() const { return name; }
    const std::vector<ASTNode*> &getParameters() const { return params; }
    ASTNode *getBody() const { return body; }

private:
    std::string name;
    std::vector<ASTNode*> params;
    ASTNode *body;
};

// Class for representing program structure
class Program : public ASTNode {
public:
    Program(const std::vector<FunctionDeclaration*> &functions) : functions(functions) {}
    virtual ~Program();
    
    const std::vector<FunctionDeclaration*> &getFunctions() const { return functions; }

private:
    std::vector<FunctionDeclaration*> functions;
};

#endif // AST_H