@echo off
rem Tests de logique hors moteur avec MSVC (a lancer depuis « x64 Native Tools Command Prompt »).
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /std:c++17 /EHsc /W4 /WX /Fo:build\ /Fe:build\test_logic.exe test_logic.cpp || exit /b 1
build\test_logic.exe
