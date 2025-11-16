/*
 * scan.cpp
 * Scanner implementation for TINY language
 * Implements DFA-based tokenization
 */

#include "scan.h"

/*****************************************************
 * Constructor
 *****************************************************/
Scanner::Scanner(const std::string& filename) 
    : linePosition(0), lineNumber(0), endOfFile(false), currentChar(' ') {
    
    sourceFile.open(filename);
    initializeReservedWords(reservedWords);
    
    if (!sourceFile.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'" << std::endl;
        endOfFile = true;
    }
}

/*****************************************************
 * Destructor
 *****************************************************/
Scanner::~Scanner() {
    if (sourceFile.is_open()) {
        sourceFile.close();
    }
}

/*****************************************************
 * Check if file was opened successfully
 *****************************************************/
bool Scanner::isOpen() const {
    return sourceFile.is_open();
}

/*****************************************************
 * Get next character from input
 *****************************************************/
char Scanner::getNextChar() {
    if (linePosition >= (int)currentLine.length()) {
        if (std::getline(sourceFile, currentLine)) {
            lineNumber++;
            linePosition = 0;
            currentLine += '\n';  // Add newline back
            return currentLine[linePosition++];
        } else {
            endOfFile = true;
            return '\0';
        }
    }
    return currentLine[linePosition++];
}

/*****************************************************
 * Put back one character
 *****************************************************/
void Scanner::ungetChar() {
    if (!endOfFile && linePosition > 0) {
        linePosition--;
    }
}

/*****************************************************
 * Check if character is whitespace
 *****************************************************/
bool Scanner::isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/*****************************************************
 * Check if character is a letter
 *****************************************************/
bool Scanner::isLetter(char c) {
    return std::isalpha(static_cast<unsigned char>(c));
}

/*****************************************************
 * Check if character is a digit
 *****************************************************/
bool Scanner::isDigit(char c) {
    return std::isdigit(static_cast<unsigned char>(c));
}

/*****************************************************
 * Skip whitespace characters
 *****************************************************/
void Scanner::skipWhitespace() {
    while (!endOfFile && isWhitespace(currentChar)) {
        currentChar = getNextChar();
    }
}

/*****************************************************
 * Skip comments enclosed in {...}
 *****************************************************/
void Scanner::skipComment() {
    // currentChar is '{'
    currentChar = getNextChar();
    
    while (!endOfFile && currentChar != '}') {
        currentChar = getNextChar();
    }
    
    if (currentChar == '}') {
        currentChar = getNextChar();  // Move past '}'
    }
}

/*****************************************************
 * Main tokenization function - implements DFA
 *****************************************************/
Token Scanner::getNextToken() {
    StateType state = START;
    Token token;
    std::string tokenString;
    token.lineNumber = lineNumber;
    
    while (state != DONE) {
        switch (state) {
            case START:
                // Skip whitespace
                skipWhitespace();
                
                if (endOfFile) {
                    state = DONE;
                    token.type = ENDFILE;
                    token.value = "EOF";
                } 
                // Skip comments
                else if (currentChar == '{') {
                    skipComment();
                    // Stay in START state to continue processing
                }
                // Numbers
                else if (isDigit(currentChar)) {
                    state = IN_NUM;
                    tokenString = "";
                    token.lineNumber = lineNumber;
                }
                // Identifiers and reserved words
                else if (isLetter(currentChar)) {
                    state = IN_ID;
                    tokenString = "";
                    token.lineNumber = lineNumber;
                }
                // Assignment operator :=
                else if (currentChar == ':') {
                    state = IN_ASSIGN;
                    token.lineNumber = lineNumber;
                }
                // Single character tokens
                else {
                    state = DONE;
                    token.lineNumber = lineNumber;
                    
                    switch (currentChar) {
                        case '=':
                            token.type = EQUAL;
                            token.value = "=";
                            break;
                        case '<':
                            token.type = LESSTHAN;
                            token.value = "<";
                            break;
                        case '+':
                            token.type = PLUS;
                            token.value = "+";
                            break;
                        case '-':
                            token.type = MINUS;
                            token.value = "-";
                            break;
                        case '*':
                            token.type = MULT;
                            token.value = "*";
                            break;
                        case '/':
                            token.type = DIV;
                            token.value = "/";
                            break;
                        case '(':
                            token.type = OPENBRACKET;
                            token.value = "(";
                            break;
                        case ')':
                            token.type = CLOSEDBRACKET;
                            token.value = ")";
                            break;
                        case ';':
                            token.type = SEMICOLON;
                            token.value = ";";
                            break;
                        case '\0':
                            token.type = ENDFILE;
                            token.value = "EOF";
                            endOfFile = true;
                            break;
                        default:
                            token.type = ERROR;
                            token.value = std::string(1, currentChar);
                            std::cerr << "Lexical error at line " << lineNumber 
                                     << ": Unknown character '" << currentChar << "'" << std::endl;
                            break;
                    }
                    currentChar = getNextChar();
                }
                break;
                
            case IN_NUM:
                // Build number token
                while (isDigit(currentChar)) {
                    tokenString += currentChar;
                    currentChar = getNextChar();
                }
                
                // Check if identifier starts with digit (error)
                if (isLetter(currentChar)) {
                    token.type = ERROR;
                    token.value = tokenString;
                    std::cerr << "Lexical error at line " << lineNumber 
                             << ": Identifier cannot start with digit: " << tokenString << std::endl;
                    
                    // Consume rest of invalid token
                    while (isLetter(currentChar) || isDigit(currentChar)) {
                        currentChar = getNextChar();
                    }
                } else {
                    token.type = NUMBER;
                    token.value = tokenString;
                }
                state = DONE;
                break;
                
            case IN_ID:
                {
                    // Build identifier or reserved word
                    while (isLetter(currentChar)) {
                        tokenString += currentChar;
                        currentChar = getNextChar();
                    }
                    
                    // Check if it's a reserved word
                    auto it = reservedWords.find(tokenString);
                    if (it != reservedWords.end()) {
                        token.type = it->second;
                        token.value = tokenString;
                    } else {
                        token.type = IDENTIFIER;
                        token.value = tokenString;
                    }
                    state = DONE;
                }
                break;
                
            case IN_ASSIGN:
                // Check if ':' is followed by '='
                currentChar = getNextChar();
                if (currentChar == '=') {
                    token.type = ASSIGN;
                    token.value = ":=";
                    currentChar = getNextChar();
                } else {
                    // ':' alone is an error in TINY
                    token.type = ERROR;
                    token.value = ":";
                    std::cerr << "Lexical error at line " << lineNumber 
                             << ": ':' must be followed by '=' to form ':='" << std::endl;
                }
                state = DONE;
                break;
                
            case DONE:
                // Should never reach here
                break;
        }
    }
    
    return token;
}

/*****************************************************
 * Scan entire file and return all tokens
 *****************************************************/
std::vector<Token> Scanner::scanAll() {
    std::vector<Token> tokens;
    Token token;
    
    do {
        token = getNextToken();
        if (token.type != ENDFILE && token.type != ERROR) {
            tokens.push_back(token);
        }
    } while (token.type != ENDFILE && !endOfFile);
    
    return tokens;
}
