# TINY Language Scanner

A professional lexical analyzer (scanner) for the TINY programming language.

## 📁 Project Structure

```
compilers/
│
├── scanner.exe              # ✅ Ready-to-run executable
│
├── source_code/             # 💻 C++ Source Files
│   ├── globals.h           - Token definitions and constants
│   ├── scan.h              - Scanner class interface
│   ├── scan.cpp            - Scanner implementation (DFA)
│   └── main.cpp            - Main driver program
│
├── test_input/              # 🧪 Test TINY Programs
│   ├── sample.tiny         - Factorial program (from course)
│   ├── test.tiny           - Comprehensive token test
│   └── error_test.tiny     - Error handling test
│
├── outputs/                 # 📄 Generated Token Files
│   ├── output.txt          - Output from sample.tiny
│   ├── test_output.txt     - Output from test.tiny
│   └── error_output.txt    - Output from error_test.tiny
│
├── build/                   # 🔨 Build Scripts
│   ├── build.bat           - Windows build script
│   ├── Makefile            - Make configuration
│   └── demo.bat            - Automated demo
│
└── documentation/           # 📚 Project Documentation
    ├── README.md                - Full technical docs
    ├── QUICKSTART.md            - Quick start guide
    ├── SUBMISSION_CHECKLIST.md  - Submission guide
    ├── PROJECT_SUMMARY.txt      - Project overview
    ├── REFERENCE.txt            - Quick reference
    └── PROJECT_STRUCTURE.txt    - Structure diagrams
```

## 🚀 Quick Start

### Build the Scanner

```batch
cd build
build.bat
cd ..
```

### Run the Scanner

```batch
scanner.exe test_input\sample.tiny outputs\output.txt
```

Or simply:
```batch
scanner.exe test_input\sample.tiny
```

### Run Demo

```batch
cd build
demo.bat
```

## 📋 Usage Examples

```batch
# Test with factorial program
scanner.exe test_input\sample.tiny outputs\output.txt

# Test all token types
scanner.exe test_input\test.tiny outputs\test_output.txt

# Test error handling
scanner.exe test_input\error_test.tiny outputs\error_output.txt

# Test your own TINY program
scanner.exe test_input\myprogram.tiny outputs\myoutput.txt
```

## ✨ Features

- ✅ Complete TINY language support (20 token types)
- ✅ DFA-based lexical analysis
- ✅ Comment handling `{...}`
- ✅ Error reporting with line numbers
- ✅ Professional formatted output
- ✅ No external dependencies

## 📖 Documentation

For detailed information, see the `documentation/` folder:

- **README.md** - Complete technical documentation
- **QUICKSTART.md** - Beginner-friendly guide
- **SUBMISSION_CHECKLIST.md** - Project submission requirements
- **REFERENCE.txt** - Quick reference card

## 🎯 Token Types Supported

**Reserved Words:** if, then, else, end, repeat, until, read, write  
**Operators:** +, -, *, /, <, =, :=  
**Delimiters:** ;, (, )  
**Identifiers:** x, fact, counter, etc.  
**Numbers:** 0, 123, 9999, etc.

## 📊 Project Status

✅ **COMPLETE** - All features implemented  
✅ **TESTED** - Multiple test cases passing  
✅ **DOCUMENTED** - Comprehensive documentation  
✅ **READY** - Ready for submission  

## 🔧 Requirements

- **Compiler:** g++ with C++11 support (MinGW, TDM-GCC, or Visual Studio)
- **Platform:** Windows
- **Dependencies:** None (standard library only)

## 📝 Project Details

- **Language:** C++
- **Lines of Code:** ~590 lines
- **Architecture:** DFA-based state machine
- **Quality:** Professional-grade implementation

## 👥 Team

Add your team member information here.

---

**For detailed instructions, see:** `documentation/QUICKSTART.md`  
**For submission help, see:** `documentation/SUBMISSION_CHECKLIST.md`

Good luck with your compiler construction project! 🎉
