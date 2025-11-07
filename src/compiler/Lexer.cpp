#include "Lexer.h"
#include <cctype>
#include <map>

static std::map<std::string, TokenType> keywords = {
    {"int", TokenType::KEYWORD},
    {"if", TokenType::KEYWORD},
    {"else", TokenType::KEYWORD},
    {"while", TokenType::KEYWORD},
    {"return", TokenType::KEYWORD}
};

Lexer::Lexer(const std::string& source) : source(source), current(0), line(1), column(1) {}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (!isAtEnd()) {
        skipWhitespace();
        if (!isAtEnd()) {
            tokens.push_back(scanToken());
        }
    }
    tokens.push_back(createToken(TokenType::END_OF_FILE, ""));
    return tokens;
}

char Lexer::peek() {
    if (isAtEnd()) return '\0';
    return source[current];
}

char Lexer::advance() {
    if (isAtEnd()) return '\0';
    char c = source[current++];
    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }
    return c;
}

bool Lexer::isAtEnd() {
    return current >= source.length();
}

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        if (std::isspace(c)) {
            advance();
        } else {
            break;
        }
    }
}

Token Lexer::createToken(TokenType type, const std::string& value) {
    return Token(type, value, line, column - value.length());
}

Token Lexer::scanToken() {
    char c = peek();
    
    if (std::isalpha(c)) {
        return scanIdentifier();
    }
    
    if (std::isdigit(c)) {
        return scanNumber();
    }
    
    advance(); // consume the character
    
    switch (c) {
        case '+': return createToken(TokenType::OPERATOR, "+");
        case '-': return createToken(TokenType::OPERATOR, "-");
        case '*': return createToken(TokenType::OPERATOR, "*");
        case '/': return createToken(TokenType::OPERATOR, "/");
        case '=': return createToken(TokenType::OPERATOR, "=");
        case '(': return createToken(TokenType::PUNCTUATION, "(");
        case ')': return createToken(TokenType::PUNCTUATION, ")");
        case '{': return createToken(TokenType::PUNCTUATION, "{");
        case '}': return createToken(TokenType::PUNCTUATION, "}");
        case ';': return createToken(TokenType::PUNCTUATION, ";");
        default: return createToken(TokenType::ERROR, std::string(1, c));
    }
}

Token Lexer::scanIdentifier() {
    std::string identifier;
    
    while (!isAtEnd() && (std::isalnum(peek()) || peek() == '_')) {
        identifier += advance();
    }
    
    // Check if it's a keyword
    if (keywords.find(identifier) != keywords.end()) {
        return createToken(TokenType::KEYWORD, identifier);
    }
    
    return createToken(TokenType::IDENTIFIER, identifier);
}

Token Lexer::scanNumber() {
    std::string number;
    
    while (!isAtEnd() && std::isdigit(peek())) {
        number += advance();
    }
    
    return createToken(TokenType::LITERAL, number);
}

Token Lexer::scanString() {
    std::string str;
    advance(); // Skip opening quote
    
    while (!isAtEnd() && peek() != '"') {
        str += advance();
    }
    
    if (isAtEnd()) {
        return createToken(TokenType::ERROR, "Unterminated string");
    }
    
    advance(); // Skip closing quote
    return createToken(TokenType::LITERAL, str);
}

Token Lexer::scanKeyword(const std::string& identifier) {
    if (keywords.find(identifier) != keywords.end()) {
        return createToken(TokenType::KEYWORD, identifier);
    }
    return createToken(TokenType::IDENTIFIER, identifier);
}