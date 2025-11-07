#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <map>
#include <vector>
#include "AST.h"

class Symbol {
public:
    std::string name;
    std::string type;
    int scope;
    bool isFunction;
    std::vector<std::string> paramTypes;  // For functions

    Symbol() : name(), type(), scope(0), isFunction(false) {}
    Symbol(const std::string& n, const std::string& t, int s, bool isFunc = false)
        : name(n), type(t), scope(s), isFunction(isFunc) {}
};

class SymbolTable {
private:
    std::map<std::string, Symbol> symbols;
    int currentScope;

public:
    SymbolTable() : currentScope(0) {}

    bool insert(const std::string& name, const std::string& type, bool isFunction = false) {
        if (symbols.find(name) != symbols.end()) {
            return false;  // Symbol already exists
        }
        symbols[name] = Symbol(name, type, currentScope, isFunction);
        return true;
    }

    Symbol* lookup(const std::string& name) {
        auto it = symbols.find(name);
        if (it != symbols.end()) {
            return &it->second;
        }
        return nullptr;
    }

    void enterScope() { currentScope++; }
    void exitScope() { currentScope--; }
};

#endif // SYMBOL_TABLE_H