// Test file demonstrating various C++ features
#include <iostream>

// Function declaration
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

// Main function with different types and operations
int main() {
    int num = 5;
    double pi = 3.14159;
    std::string message = "Hello, World!";
    
    // Test arithmetic and type conversion
    double result = num * pi;
    
    // Test function call
    int fact = factorial(num);
    
    // Test conditional and loop
    if (fact > 0) {
        for (int i = 0; i < 3; i++) {
            std::cout << message << std::endl;
        }
    }
    
    return 0;
}