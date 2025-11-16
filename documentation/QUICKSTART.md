# TINY Scanner - Quick Start Guide

## How to Build and Run

### Step 1: Build the Scanner

**Option A - Using the build script (Easiest):**
```
Double-click build.bat
```

**Option B - Using command line:**
```batch
g++ -std=c++11 -Wall -Wextra -O2 -o scanner.exe main.cpp scan.cpp
```

### Step 2: Run the Scanner

```batch
scanner.exe sample.tiny
```

Or specify a custom output file:
```batch
scanner.exe sample.tiny my_output.txt
```

## What You'll Get

The scanner will:
1. ✅ Display tokens on the screen with line numbers
2. ✅ Write formatted token list to output.txt
3. ✅ Report any lexical errors found

## Example Output

For the input:
```
read x;
if 0 < x then
    fact := 1
end
```

You get:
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
end                 END                 
```

## Files Included

| File | Purpose |
|------|---------|
| `scanner.exe` | Compiled executable |
| `sample.tiny` | Sample factorial program |
| `test.tiny` | Comprehensive test of all tokens |
| `output.txt` | Token output (generated) |

## Testing Your Scanner

1. **Test with provided sample:**
   ```batch
   scanner.exe sample.tiny
   ```

2. **Test all token types:**
   ```batch
   scanner.exe test.tiny
   ```

3. **Create your own test:**
   Create a file `mytest.tiny` with TINY code and run:
   ```batch
   scanner.exe mytest.tiny
   ```

## Common Issues

### "Error: Could not open file"
- Make sure the input file exists
- Check the file path is correct
- File should have .tiny extension (or any text file)

### "g++ is not recognized"
- You need to install MinGW or TDM-GCC
- Download from: https://jmeubank.github.io/tdm-gcc/
- After installation, restart your command prompt

### Build errors
- Make sure you have all files: main.cpp, scan.cpp, globals.h, scan.h
- Check that you're using C++11 or higher

## Project Deliverables Checklist

For your submission, include:

- ✅ **Executable**: scanner.exe
- ✅ **Source files**: 
  - globals.h
  - scan.h
  - scan.cpp
  - main.cpp
- ✅ **Build script**: build.bat
- ✅ **Test files**: sample.tiny, test.tiny
- ✅ **Sample output**: output.txt, test_output.txt
- ✅ **Screenshots**: Run the scanner and take screenshots showing:
  - Successful build
  - Scanner running on sample.tiny
  - Output file contents
- ✅ **Documentation**: README.md (this file)

## Screenshots to Include

### Screenshot 1: Building the Scanner
```
Run: build.bat
Show: Successful compilation message
```

### Screenshot 2: Running the Scanner
```
Run: scanner.exe sample.tiny
Show: Token list displayed on console
```

### Screenshot 3: Output File
```
Open: output.txt in Notepad
Show: Formatted token list
```

### Screenshot 4: Testing All Tokens
```
Run: scanner.exe test.tiny
Show: All 91 tokens recognized correctly
```

## Advanced Usage

### Process multiple files
```batch
scanner.exe program1.tiny output1.txt
scanner.exe program2.tiny output2.txt
scanner.exe program3.tiny output3.txt
```

### Redirect output
```batch
scanner.exe sample.tiny > console_output.txt
```

## Understanding the Output

Each token shows:
- **Token Value**: The actual text from source code
- **Token Type**: The category (IDENTIFIER, NUMBER, IF, etc.)
- **Line Number**: Where it appears in the source file (console only)

## Supported Tokens

| Category | Examples |
|----------|----------|
| Keywords | if, then, else, end, repeat, until, read, write |
| Operators | +, -, *, /, <, =, := |
| Delimiters | ;, (, ) |
| Identifiers | x, fact, counter, myVar |
| Numbers | 0, 123, 9999 |
| Comments | { this is skipped } |

## Need Help?

Check the full README.md for:
- Complete TINY language specification
- Detailed implementation notes
- DFA state diagrams explanation
- Troubleshooting guide

---
**Good luck with your compiler project! 🚀**
