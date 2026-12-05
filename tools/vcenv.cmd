@echo off
rem Runs a command inside the MSVC x64 developer environment (cl, cmake and ninja on PATH).
rem   tools\vcenv.cmd cl /nologo /c foo.cpp
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT (echo Visual Studio with the C++ workload was not found.& exit /b 1)
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul || exit /b 1
%*
