@echo off
rem blindkey launcher for Windows.  Put the camera in service mode first.
rem Example: run.bat probe
rem          run.bat fetch --window work\blindkey\window.bin
rem          run.bat scan  --window work\blindkey\window.bin --pkg fw\S5m2XV27.bin
setlocal
chcp 65001 >nul
set PYTHONUTF8=1
cd /d "%~dp0"

rem Prefer a local virtualenv if present; otherwise use PATH python.
set "PY=python"
if exist "%~dp0.venv\Scripts\python.exe" set "PY=%~dp0.venv\Scripts\python.exe"

"%PY%" blindkey.py %*
exit /b %errorlevel%
