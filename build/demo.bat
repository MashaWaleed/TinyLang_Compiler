@echo off
REM Demo script - Shows all features of the TINY Scanner

echo.
echo ================================================================
echo            TINY LANGUAGE SCANNER - DEMONSTRATION
echo ================================================================
echo.
echo This demo will show all features of the scanner
echo.
pause

REM Check if scanner exists
if not exist ..\scanner.exe (
    echo Error: scanner.exe not found!
    echo Please run build.bat first.
    pause
    exit /b 1
)

echo.
echo ================================================================
echo TEST 1: Scanning Sample Factorial Program
echo ================================================================
echo.
echo Input file: test_input\sample.tiny
echo Output file: outputs\output.txt
echo.
pause

..\scanner.exe ..\test_input\sample.tiny ..\outputs\output.txt

echo.
echo ----------------------------------------------------------------
echo Opening output file...
echo ----------------------------------------------------------------
timeout /t 2 >nul
type ..\outputs\output.txt
echo.
pause

echo.
echo ================================================================
echo TEST 2: Comprehensive Token Test
echo ================================================================
echo.
echo Input file: test_input\test.tiny
echo Output file: outputs\test_output.txt
echo.
echo This test includes:
echo   - All reserved words
echo   - All special symbols
echo   - Identifiers and numbers
echo   - Complete program structures
echo   - Comments
echo.
pause

..\scanner.exe ..\test_input\test.tiny ..\outputs\test_output.txt

echo.
echo ----------------------------------------------------------------
echo First 20 lines of output...
echo ----------------------------------------------------------------
timeout /t 2 >nul
powershell -Command "Get-Content ..\outputs\test_output.txt | Select-Object -First 30"
echo.
pause

echo.
echo ================================================================
echo                    DEMONSTRATION COMPLETE
echo ================================================================
echo.
echo Files generated:
echo   - outputs\output.txt (factorial program tokens)
echo   - outputs\test_output.txt (comprehensive test tokens)
echo.
echo You can now:
echo   1. View the output files in Notepad
echo   2. Create your own TINY programs in test_input\
echo   3. Test with: ..\scanner.exe test_input\yourfile.tiny outputs\output.txt
echo.
echo ================================================================
echo.
pause
