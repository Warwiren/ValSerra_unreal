@echo off
rem Joue la demonstration sans intervention (pilote automatique -VSAutoPilot, voir Source\ValSerraHD2D\Private\VSAutoPilot.cpp) :
rem exploration + reglages 1-5 + collisions + combat jusqu'a la victoire + retour, avec captures reelles.
rem Resultats : Saved\ValSerra\AutoPilot\*.png et autopilot_report.txt. Code de sortie 0 = PASS.
call "%~dp0_Env.bat" || exit /b 1
set "OUT=%PROJ_DIR%Saved\ValSerra\AutoPilot"
if exist "%OUT%" rmdir /s /q "%OUT%"
"%UE_EDITOR%" "%PROJ%" -game -windowed -ResX=1600 -ResY=900 -VSAutoPilot -log -unattended -nosplash -NoVerifyGC
if not exist "%OUT%\autopilot_report.txt" (
  echo [ValSerra] Aucun rapport : le jeu s'est arrete avant la fin. Journal : "%PROJ_DIR%Saved\Logs\ValSerraHD2D.log"
  exit /b 2
)
type "%OUT%\autopilot_report.txt"
findstr /c:"AUTOPILOT RESULT: PASS" "%OUT%\autopilot_report.txt" >nul
if errorlevel 1 (
  echo [ValSerra] Pilote automatique : ECHEC
  exit /b 1
)
echo [ValSerra] Pilote automatique : PASS - captures dans "%OUT%"
exit /b 0
