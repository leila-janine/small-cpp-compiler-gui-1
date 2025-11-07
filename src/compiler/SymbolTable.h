#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <map>
#include <vector>
#include "AST.h"
#include <iostream> // <-- For std::cout
#include <iomanip>  // <-- For std::setw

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
    
    // --- THIS IS THE PRINT FUNCTION FOR THE GUI ---
    void print() const {
        // Print header
        std::cout << "   " 
                  << std::left << std::setw(20) << "Name"
                  << std::left << std::setw(15) << "Type"
                  << std::left << std::setw(10) << "Scope"
                  << "Details" << std::endl;
        std::cout << "   " << std::string(60, '-') << std::endl;

        // Iterate over the map and print each symbol
        for (const auto& pair : symbols) {
            const Symbol& s = pair.second;
            std::cout << "   " 
                      << std::left << std::setw(20) << s.name
                      << std::left << std::setw(15) << s.type
                      << std::left << std::setw(10) << s.scope;
            if (s.isFunction) {
                std::cout << "Function (Params: " << s.paramTypes.size() << ")";
            } else {
                std::cout << "Variable";
            }
            std::cout << std::endl;
        }
    }
};

#endif // SYMBOL_TABLE_H