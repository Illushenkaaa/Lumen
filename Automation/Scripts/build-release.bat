@echo off
setlocal
python "%~dp0automation.py" build --configuration Release
set "build_status=%errorlevel%"
pause
exit /b %build_status%
