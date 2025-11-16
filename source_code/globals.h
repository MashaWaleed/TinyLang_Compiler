/*
 * globals.h
 * Global types and constants for TINY scanner
 */

#ifndef _GLOBALS_H_
#define _GLOBALS_H_

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <map>

/*****************************************************
 * Token Types for TINY Language
 *****************************************************/
enum TokenType {
    // Reserved words
    IF, THEN, ELSE, END, REPEAT, UNTIL, READ, WRITE,
    
    // Special symbols
    SEMICOLON,      // ;
    ASSIGN,         // :=
    LESSTHAN,       // <
    EQUAL,          // =
    PLUS,           // +
    MINUS,          // -
    MULT,           // *
    DIV,            // /
    OPENBRACKET,    // (
    CLOSEDBRACKET,  // )
    
    // Multi-character tokens
    IDENTIFIER,     // variable names
    NUMBER,         // integer constants
    
    // Special tokens
    ENDFILE,        // end of file
    ERROR           // error token
};

/*****************************************************
 * Token Structure
 *****************************************************/
struct Token {
    TokenType type;
    std::string value;
    int lineNumber;
    
    Token() : type(ERROR), value(""), lineNumber(0) {}
    Token(TokenType t, const std::string& v, int line) 
        : type(t), value(v), lineNumber(line) {}
};

/*****************************************************
 * DFA States
 *****************************************************/
enum StateType {
    START,          // Initial state
    IN_COMMENT,     // Inside a comment
    IN_NUM,         // Reading a number
    IN_ID,          // Reading an identifier
    IN_ASSIGN,      // Read ':', checking for '='
    DONE            // Token completed
};

/*****************************************************
 * Utility Functions
 *****************************************************/

// Convert token type to string for output
inline std::string tokenTypeToString(TokenType type) {
    switch(type) {
        case IF: return "IF";
        case THEN: return "THEN";
        case ELSE: return "ELSE";
        case END: return "END";
        case REPEAT: return "REPEAT";
        case UNTIL: return "UNTIL";
        case READ: return "READ";
        case WRITE: return "WRITE";
        case SEMICOLON: return "SEMICOLON";
        case ASSIGN: return "ASSIGN";
        case LESSTHAN: return "LESSTHAN";
        case EQUAL: return "EQUAL";
        case PLUS: return "PLUS";
        case MINUS: return "MINUS";
        case MULT: return "MULT";
        case DIV: return "DIV";
        case OPENBRACKET: return "OPENBRACKET";
        case CLOSEDBRACKET: return "CLOSEDBRACKET";
        case IDENTIFIER: return "IDENTIFIER";
        case NUMBER: return "NUMBER";
        case ENDFILE: return "ENDFILE";
        case ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

// Map reserved words to their token types
inline void initializeReservedWords(std::map<std::string, TokenType>& reservedWords) {
    reservedWords["if"] = IF;
    reservedWords["then"] = THEN;
    reservedWords["else"] = ELSE;
    reservedWords["end"] = END;
    reservedWords["repeat"] = REPEAT;
    reservedWords["until"] = UNTIL;
    reservedWords["read"] = READ;
    reservedWords["write"] = WRITE;
}

#endif
