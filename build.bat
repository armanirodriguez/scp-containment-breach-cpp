@echo off
rem Configures and builds the game into build\ (needs Visual Studio with the C++ workload).
call "%~dp0tools\vcenv.cmd" cmake -S "%~dp0." -B "%~dp0build" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo || exit /b 1
call "%~dp0tools\vcenv.cmd" cmake --build "%~dp0build" || exit /b 1
