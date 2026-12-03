@echo off
rem Joue le jeu sans intervention (pilote automatique -VSAutoPilot, voir Source\ValSerraHD2D\Private\VSAutoPilot.cpp), avec captures reelles.
rem   AutoPlay.bat                                essai d'Aren sur la carte de demarrage : marche et attente dans les 4 directions
rem                                               (carte : Config\UserEngine.ini local s'il existe, sinon L_Exploration)
rem   AutoPlay.bat demo                           demo complete : exploration + reglages 1-5 + collisions + combat + retour
rem   AutoPlay.bat look                           essais d'etalonnage sur la carte de demarrage : VS_EXTRA_ARGS=-VSLookSet="a;b;c" (voir VSLook.h)
rem   AutoPlay.bat /Game/Chemin/Niveau explore    autre niveau, exploration seule
rem   AutoPlay.bat /Game/Chemin/Niveau sprite     autre niveau, essai d'Aren
rem   Options supplementaires du jeu : variable VS_EXTRA_ARGS (ex. planche d'essai -VSHeroSheet=/Game/ArtLocal/Aren/T_Aren_Walk_48 -VSHeroCell=48)
rem Resultats : Saved\ValSerra\AutoPilot\*.png et autopilot_report.txt. Code de sortie 0 = PASS.
call "%~dp0_Env.bat" || exit /b 1
set "OUT=%PROJ_DIR%Saved\ValSerra\AutoPilot"
set "MAP=%~1"
set "MODE=%~2"
if /i "%MAP%"=="look" (
  set "MAP="
  set "MODE=look"
)
if /i "%MAP%"=="demo" (
  set "MAP=/Game/ValSerra/Maps/L_Exploration"
  set "MODE=full"
)
if not defined MODE set "MODE=sprite"
if exist "%OUT%" rmdir /s /q "%OUT%"
"%UE_EDITOR%" "%PROJ%" %MAP% -game -windowed -ResX=1600 -ResY=900 -VSAutoPilot -VSAutoPilotMode=%MODE% %VS_EXTRA_ARGS% -log -unattended -nosplash -NoVerifyGC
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
