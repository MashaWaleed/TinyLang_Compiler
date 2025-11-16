/*
 * scan.h
 * Scanner interface for TINY language
 */

#ifndef _SCAN_H_
#define _SCAN_H_

#include "globals.h"
#include <vector>

/*****************************************************
 * Scanner Class
 * Implements DFA-based lexical analysis for TINY
 *****************************************************/
class Scanner {
private:
    std::ifstream sourceFile;           // Input file stream
    std::string currentLine;            // Current line being scanned
    int linePosition;                   // Position in current line
    int lineNumber;                     // Current line number
    bool endOfFile;                     // EOF flag
    char currentChar;                   // Current character
    std::map<std::string, TokenType> reservedWords;  // Reserved word lookup
    
    // Helper methods
    char getNextChar();                 // Get next character from input
    void ungetChar();                   // Put back one character
    bool isWhitespace(char c);          // Check if character is whitespace
    bool isLetter(char c);              // Check if character is letter
    bool isDigit(char c);               // Check if character is digit
    void skipWhitespace();              // Skip whitespace characters
    void skipComment();                 // Skip comments {...}
    
public:
    Scanner(const std::string& filename);
    ~Scanner();
    
    bool isOpen() const;                // Check if file opened successfully
    Token getNextToken();               // Main scanning function - returns next token
    std::vector<Token> scanAll();       // Scan entire file and return all tokens
};

#endif
