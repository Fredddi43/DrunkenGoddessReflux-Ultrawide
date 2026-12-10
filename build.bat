@echo off
setlocal

where g++ >nul 2>nul
if %ERRORLEVEL%==0 (
    echo Building version.dll with MinGW-w64 g++...
    g++ -shared -O2 -Wall -Wextra -Werror -static-libgcc -static-libstdc++ version.cpp version.def -o version.dll
    if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%
    echo Built version.dll successfully.
    exit /b 0
)

where cl >nul 2>nul
if %ERRORLEVEL%==0 (
    echo Building version.dll with MSVC cl...
    cl /nologo /O2 /W4 /WX /LD /EHsc version.cpp /link /DEF:version.def /OUT:version.dll
    if %ERRORLEVEL% neq 0 exit /b %ERRORLEVEL%
    del /q version.obj version.exp version.lib 2>nul
    echo Built version.dll successfully.
    exit /b 0
)

echo ERROR: Neither g++ (MinGW-w64) nor cl (MSVC Developer Command Prompt) was found on PATH.
exit /b 1
