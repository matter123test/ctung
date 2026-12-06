@echo off

REM configurations: debug | release

if "%~1"=="debug" (
    set "CONFIG=debug"
) else if "%~1"=="release" (
    set "CONFIG=release"
) else (
    echo usage: %~xn0 debug^|release
    exit
)

call build.bat %CONFIG%

if not %RETURN_CODE%==0 (
    exit
)

set "NAME=sandbox/tung_sandbox.exe"
set "PATH=build/%CONFIG%/%NAME%"

"%PATH%"
