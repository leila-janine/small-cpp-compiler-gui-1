#include "ErrorReporter.h"
#include <iostream>
#include <string>

void ErrorReporter::reportError(const std::string& message, int line, int column) {
    std::cerr << "Error: " << message << " at line " << line << ", column " << column << std::endl;
}

void ErrorReporter::reportWarning(const std::string& message, int line, int column) {
    std::cerr << "Warning: " << message << " at line " << line << ", column " << column << std::endl;
}

void ErrorReporter::reportInfo(const std::string& message) {
    std::cout << "Info: " << message << std::endl;
}