@echo off

if "%~1"=="debug" (
    echo configuration: debug
    set CONFIG=debug
) else if "%~1"=="release" (
    echo configuration: release
    set CONFIG=release
) else if "%~1"=="clean" (
    rmdir /s /q build
    exit
) else (
    echo usage: %~xn0 debug^|release
    exit
)

echo building...

REM generate compile_commands for clang lsp
if not exist "build/compile_commands.json" (
    echo generating compile commands...
    cmake --preset windows-x86_64
    echo generated compile commands!
)

cmake --preset %CONFIG%

set BUILD_DIR=build/%CONFIG%
cmake --build %BUILD_DIR% --parallel

set "RETURN_CODE=%ERRORLEVEL%"

if not %RETURN_CODE%==0 (
    echo build complete with errors!
    exit
)

echo build complete without errors!
