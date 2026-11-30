@echo off
setlocal
cd /d "%~dp0" || exit /b 1
cls
if exist "logo.txt" type "logo.txt"
echo.
echo Checking for g++...
where g++ >nul 2>&1
if errorlevel 1 (
    echo ERROR: g++ was not found on PATH.
    pause
    exit /b 1
)
echo Checking success!
echo Checking version
g++ --version
if errorlevel 1 (
    echo ERROR: Could not run g++.
    pause
    exit /b 1
)
echo.
echo Version good.
pause
cls
echo Compiling...

if not exist "Build" mkdir "Build"
if errorlevel 1 (
    echo ERROR: Could not create the Build directory.
    pause
    exit /b 1
)

g++ ^
-shared ^
-std=c++17 ^
-O2 ^
-Wall ^
-Wextra ^
-I"./Lua" ^
-I"./BasicAPI" ^
"-I./CoreProvider" ^
"./BasicAPI/Implementation.cpp" ^
"./CoreProvider/CoreProviderAPI.cpp" ^
"./CoreProvider/Geometry.cpp" ^
-o "./Build/CoreProviderAPI.dll"
if errorlevel 1 (
    echo.
    echo ERROR: Compilation failed.
    pause
    exit /b 1
)
echo.
echo Compilation complete!
pause