@echo off
setlocal
title Raging Racer - First Playable
powershell.exe -NoProfile -File "%~dp0tools\FirstPlayable.ps1" %*
set "RR_EXIT=%ERRORLEVEL%"
echo.
if not "%RR_EXIT%"=="0" echo Assistant failed with exit code %RR_EXIT%. See console and Saved\FirstPlayableAssistant.
pause
exit /b %RR_EXIT%
