@echo off

set CONFIG=debug

call build.bat %CONFIG% 

set "BUILD_DIR=build/%CONFIG%"
set "MTB_TEST_EXEC=%BUILD_DIR%/mtb/test/mtb_test.exe"

"%MTB_TEST_EXEC%"
