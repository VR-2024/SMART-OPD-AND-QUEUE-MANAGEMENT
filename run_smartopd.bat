@echo off
title SmartOPD Terminal - Hospital Queue Management System

echo.
echo ================================================================
echo                    SMARTOPD TERMINAL LAUNCHER
echo              Hospital OPD Queue Management System
echo                     Terminal Interface
echo ================================================================
echo.
echo Welcome to SmartOPD Terminal Interface
echo.
echo Features:
echo    * Patient Registration with Smart Priority
echo    * Real-time Queue Management  
echo    * Doctor Panel with Advanced Controls
echo    * Patient Status Tracking
echo.
echo Starting application in new window...
echo.

REM Start the application in a new command window
start "SmartOPD Terminal" cmd /k "SmartOPD_Static.exe"

echo Application started in new window.
echo You can close this launcher window.
echo.
pause