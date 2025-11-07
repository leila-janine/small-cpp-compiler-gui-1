#include "SymbolTable.h"
#include <iostream>
#include <unordered_map>
#include <string>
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
    SymbolTable() {
        scopeLevels.push_back(0); // Global scope
    }

    void enterScope() {
        scopeLevels.push_back(scopeLevels.back() + 1);
    }

    void exitScope() {
        if (scopeLevels.size() > 1) {
            scopeLevels.pop_back();
        }
    }

    void define(const std::string& name, const std::string& type) {
        if (symbols.find(name) != symbols.end()) {
            std::cerr << "Error: Symbol '" << name << "' already defined in this scope." << std::endl;
            return;
        }
        symbols[name] = Symbol(name, type, scopeLevels.back());
    }

    Symbol* lookup(const std::string& name) {
        auto it = symbols.find(name);
        if (it != symbols.end()) {
            return &it->second;
        }
        return nullptr;
    }

    void printSymbols() const {
        for (const auto& pair : symbols) {
            const Symbol& symbol = pair.second;
            std::cout << "Name: " << symbol.name << ", Type: " << symbol.type << ", Scope Level: " << symbol.scopeLevel << std::endl;
        }
    }
};