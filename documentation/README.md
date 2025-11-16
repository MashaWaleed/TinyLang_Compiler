# TINY Language Scanner

A professional lexical analyzer (scanner) for the TINY programming language, implemented in C++ as part of a compiler construction project.

## Project Description

This scanner performs lexical analysis on TINY language source code, breaking it down into tokens for use in subsequent compiler phases (parsing, semantic analysis, etc.).

### Features

- **DFA-based tokenization** - Implements deterministic finite automaton for efficient scanning
- **Complete TINY language support** - Handles all tokens, reserved words, and special symbols
- **Comment handling** - Properly skips comments enclosed in `{...}`
- **Error reporting** - Reports lexical errors with line numbers
- **Professional code structure** - Modular design following compiler construction best practices
- **Windows executable** - Compiles to standalone .exe requiring no additional dependencies

## TINY Language Specification

### Token Types

| Category | Tokens |
|----------|--------|
| Reserved Words | `if`, `then`, `else`, `end`, `repeat`, `until`, `read`, `write` |
| Special Symbols | `;`, `:=`, `<`, `=`, `+`, `-`, `*`, `/`, `(`, `)` |
| Identifiers | One or more letters (e.g., `x`, `fact`, `count`) |
| Numbers | One or more digits (e.g., `0`, `123`, `456`) |
| Comments | `{...}` - Not tokenized, skipped during scanning |

### Lexical Conventions

- Comments are enclosed in curly brackets `{...}` and cannot be nested
- Whitespace (spaces, tabs, newlines) is ignored except as token separators
- Identifiers consist of letters only
- Numbers consist of digits only
- The assignment operator is `:=` (two characters)

## File Structure

```
compilers/
├── globals.h       - Token type definitions and global constants
├── scan.h          - Scanner class interface
├── scan.cpp        - Scanner implementation (DFA logic)
├── main.cpp        - Driver program
├── sample.tiny     - Sample TINY program (factorial)
├── build.bat       - Windows build script
├── Makefile        - Build configuration (requires make)
└── README.md       - This file
```

## Building the Scanner

### Option 1: Using build.bat (Recommended for Windows)

1. Double-click `build.bat`, or run from command prompt:
   ```batch
   build.bat
   ```

### Option 2: Using Make

If you have `make` installed:
```batch
make
```

### Option 3: Manual Compilation

```batch
g++ -std=c++11 -Wall -Wextra -O2 -o scanner.exe main.cpp scan.cpp
```

### Requirements

- **C++ Compiler**: MinGW-w64, TDM-GCC, or Visual Studio
- **C++ Standard**: C++11 or higher
- Download MinGW: [TDM-GCC](https://jmeubank.github.io/tdm-gcc/)

## Usage

### Basic Usage

```batch
scanner.exe input_file.tiny
```

This will:
- Read TINY source code from `input_file.tiny`
- Display tokens on the console
- Write tokens to `output.txt`

### Specify Output File

```batch
scanner.exe input_file.tiny my_output.txt
```

### Example

```batch
scanner.exe sample.tiny
```

## Input/Output Format

### Input (sample.tiny)

```
{ Sample program in TINY language - computes factorial }
read x; { input an integer }
if 0 < x then { don't compute if x <= 0 }
    fact := 1;
    repeat
        fact := fact * x;
        x := x - 1
    until x = 0;
    write fact { output factorial of x }
end
```

### Output (output.txt)

```
Token Value         Token Type          
----------------------------------------
read                READ                
x                   IDENTIFIER          
;                   SEMICOLON           
if                  IF                  
0                   NUMBER              
<                   LESSTHAN            
x                   IDENTIFIER          
then                THEN                
fact                IDENTIFIER          
:=                  ASSIGN              
1                   NUMBER              
;                   SEMICOLON           
...
```

## Implementation Details

### DFA States

The scanner implements a finite state machine with the following states:

- **START** - Initial state, determines next state based on current character
- **IN_NUM** - Reading a numeric constant
- **IN_ID** - Reading an identifier or reserved word
- **IN_ASSIGN** - Read `:`, checking for `=` to form `:=`
- **IN_COMMENT** - Inside a comment block `{...}`
- **DONE** - Token completed and ready to return

### Scanner Algorithm

1. Skip whitespace and comments
2. Determine token type based on first character
3. Transition to appropriate DFA state
4. Accumulate characters until token is complete
5. Check if identifier is a reserved word
6. Return token with type and value

### Error Handling

The scanner detects and reports:
- Unknown characters
- Incomplete assignment operator (`:` without `=`)
- Identifiers starting with digits
- Unclosed comments (reports at EOF)

## Testing

Run the scanner on the provided sample program:

```batch
scanner.exe sample.tiny
```

Create your own test files:

```
{ Test program }
read num;
if num < 10 then
    write num
end
```

## Project Deliverables

✅ **Executable** - `scanner.exe` (Windows compatible)  
✅ **Source Code** - `globals.h`, `scan.h`, `scan.cpp`, `main.cpp`  
✅ **Build Scripts** - `build.bat`, `Makefile`  
✅ **Test File** - `sample.tiny`  
✅ **Documentation** - This README with screenshots instructions

## Academic Information

- **Course**: Compiler Construction
- **Project**: Scanner/Lexical Analyzer for TINY Language
- **Language**: C++
- **Platform**: Windows

## Authors

Developed as part of a compiler construction course project.

## License

Educational use only.
