@echo off

REM configurations: debug | release

if "%~1"=="debug" (
    set "CONFIG=debug"
) else if "%~1"=="release" (
    set "CONFIG=release"
) else if "%~1"=="test" (
    call scripts/test.bat
    exit
) else if "%~1"=="examples" (
    set "EXAMPLE_NAME=%~2"
    call build.bat debug
    call scripts/examples.bat
    exit
) else (
    echo usage: %~xn0 debug^|release|test|examples
    exit
)

call build.bat %CONFIG%

if not %RETURN_CODE%==0 (
    exit
)

set "NAME=sandbox/tung_sandbox.exe"
set "PATH=build/%CONFIG%/%NAME%"

"%PATH%"
