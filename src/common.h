#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <set>

// Common definitions and includes used throughout the compiler

// Error codes for the compiler
enum class ErrorCode {
    SUCCESS,
    LEXICAL_ERROR,
    SYNTAX_ERROR,
    SEMANTIC_ERROR,
    RUNTIME_ERROR
};

// Function to print error messages
void printError(const std::string& message, ErrorCode code) {
    std::cerr << "Error: " << message << " (Code: " << static_cast<int>(code) << ")" << std::endl;
}

#endif // COMMON_H