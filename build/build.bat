@echo off
REM Build script for TINY Scanner (Windows)
REM Compiles the scanner without requiring make

echo ========================================
echo TINY Language Scanner - Build Script
echo ========================================
echo.

REM Check if g++ is available
where g++ >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo Error: g++ compiler not found!
    echo Please install MinGW or TDM-GCC
    echo Download from: https://jmeubank.github.io/tdm-gcc/
    pause
    exit /b 1
)

echo Compiling scanner...
echo.

REM Compile the scanner (source files are in source_code directory)
g++ -std=c++11 -Wall -Wextra -O2 -o ..\scanner.exe ..\source_code\main.cpp ..\source_code\scan.cpp

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Build successful!
    echo ========================================
    echo Executable: scanner.exe
    echo.
    echo Usage:
    echo   scanner.exe input_file.tiny [output_file.txt]
    echo.
    echo Example:
    echo   scanner.exe sample.tiny
    echo.
) else (
    echo.
    echo ========================================
    echo Build failed!
    echo ========================================
    pause
    exit /b 1
)

pause
