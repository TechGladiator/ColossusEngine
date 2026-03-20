@echo off
setlocal

set "SCRIPT_DIR=%~dp0"
cmake -P "%SCRIPT_DIR%CMake\GenerateProjectFiles.cmake"
if errorlevel 1 exit /b %errorlevel%

echo Generated project files:
echo   %SCRIPT_DIR%ColossusEngine.sln
echo   %SCRIPT_DIR%ProjectFiles\ColossusEditor.vcxproj
echo   %SCRIPT_DIR%ProjectFiles\ColossusSandbox.vcxproj
