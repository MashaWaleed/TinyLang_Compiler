/*
 * main.cpp
 * Main driver program for TINY language scanner
 * 
 * Usage: scanner <input_file> [output_file]
 * 
 * Reads TINY source code from input_file and writes
 * token list to output_file (default: output.txt)
 */

#include "scan.h"
#include <iomanip>

/*****************************************************
 * Print usage information
 *****************************************************/
void printUsage(const char* programName) {
    std::cout << "TINY Language Scanner" << std::endl;
    std::cout << "=====================" << std::endl;
    std::cout << "Usage: " << programName << " <input_file> [output_file]" << std::endl;
    std::cout << std::endl;
    std::cout << "Arguments:" << std::endl;
    std::cout << "  input_file   - TINY source code file to scan" << std::endl;
    std::cout << "  output_file  - Output file for tokens (default: output.txt)" << std::endl;
}

/*****************************************************
 * Write tokens to output file
 *****************************************************/
void writeTokensToFile(const std::vector<Token>& tokens, const std::string& outputFilename) {
    std::ofstream outputFile(outputFilename);
    
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not open output file '" << outputFilename << "'" << std::endl;
        return;
    }
    
    outputFile << "TINY Language Scanner Output" << std::endl;
    outputFile << "=============================" << std::endl;
    outputFile << std::endl;
    outputFile << std::left << std::setw(20) << "Token Value" 
               << std::setw(20) << "Token Type" << std::endl;
    outputFile << std::string(40, '-') << std::endl;
    
    for (const Token& token : tokens) {
        outputFile << std::left << std::setw(20) << token.value 
                   << std::setw(20) << tokenTypeToString(token.type) << std::endl;
    }
    
    outputFile << std::endl;
    outputFile << "Total tokens: " << tokens.size() << std::endl;
    
    outputFile.close();
    std::cout << "Tokens written to '" << outputFilename << "'" << std::endl;
}

/*****************************************************
 * Display tokens on console
 *****************************************************/
void displayTokens(const std::vector<Token>& tokens) {
    std::cout << std::endl;
    std::cout << "Scanned Tokens:" << std::endl;
    std::cout << "===============" << std::endl;
    std::cout << std::left << std::setw(20) << "Token Value" 
              << std::setw(20) << "Token Type" 
              << std::setw(10) << "Line" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    
    for (const Token& token : tokens) {
        std::cout << std::left << std::setw(20) << token.value 
                  << std::setw(20) << tokenTypeToString(token.type)
                  << std::setw(10) << token.lineNumber << std::endl;
    }
    
    std::cout << std::endl;
    std::cout << "Total tokens: " << tokens.size() << std::endl;
}

/*****************************************************
 * Main function
 *****************************************************/
int main(int argc, char* argv[]) {
    // Check command line arguments
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::string inputFilename = argv[1];
    std::string outputFilename = (argc >= 3) ? argv[2] : "output.txt";
    
    std::cout << "TINY Language Scanner" << std::endl;
    std::cout << "=====================" << std::endl;
    std::cout << "Input file:  " << inputFilename << std::endl;
    std::cout << "Output file: " << outputFilename << std::endl;
    std::cout << std::endl;
    
    // Create scanner
    Scanner scanner(inputFilename);
    
    if (!scanner.isOpen()) {
        std::cerr << "Error: Failed to open input file." << std::endl;
        return 1;
    }
    
    std::cout << "Scanning source file..." << std::endl;
    
    // Scan all tokens
    std::vector<Token> tokens = scanner.scanAll();
    
    std::cout << "Scanning complete!" << std::endl;
    
    // Display tokens on console
    displayTokens(tokens);
    
    // Write tokens to output file
    writeTokensToFile(tokens, outputFilename);
    
    std::cout << std::endl;
    std::cout << "Done!" << std::endl;
    
    return 0;
}
