@echo off
set ARG1="%~1"

if "%ARG1%"=="" (
    echo You must provide an argument.
    echo Usage: example.bat [argument]
    exit /b 1
)

clang -o bin/ray.exe src/%ARG1%.c -Iinclude -Llib -lraylibdll 