@echo off
setlocal
if not exist build mkdir build

g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src\*.cpp -o build\StackTextEditor.exe
if %errorlevel% neq 0 (
	echo Build failed.
	exit /b %errorlevel%
)

echo Build succeeded: build\StackTextEditor.exe
endlocal
