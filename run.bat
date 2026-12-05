@echo off
rem Starts the game from this folder, where it finds its GFX, SFX and Data folders, options.ini and Saves.
cd /d "%~dp0"
if not exist "build\bin\scpcb.exe" (echo The game is not built yet: run build.bat first.& pause & exit /b 1)
"build\bin\scpcb.exe" %*
