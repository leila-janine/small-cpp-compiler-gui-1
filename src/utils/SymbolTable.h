#ifndef SYMBOLTABLE_H
#define SYMBOLTABLE_H

#include <string>
#include <unordered_map>
#include <vector>

class Symbol {
public:
    std::string name;
    std::string type;
    int scopeLevel;

    Symbol(const std::string& name, const std::string& type, int scopeLevel)
        : name(name), type(type), scopeLevel(scopeLevel) {}
};

class SymbolTable {
private:
    std::unordered_map<std::string, Symbol> symbols;
    std::vector<int> scopeLevels;

public:
    SymbolTable();

    void enterScope();
    void exitScope();
    void define(const std::string& name, const std::string& type);
    Symbol lookup(const std::string& name);
    bool isDefined(const std::string& name);
};

#endif // SYMBOLTABLE_H