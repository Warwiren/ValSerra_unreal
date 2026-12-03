@echo off
rem Joue la demonstration sans intervention (pilote automatique -VSAutoPilot, voir Source\ValSerraHD2D\Private\VSAutoPilot.cpp) :
rem exploration + reglages 1-5 + collisions + combat jusqu'a la victoire + retour, avec captures reelles.
rem   AutoPlay.bat                                    demo complete (L_Exploration puis L_Battle)
rem   AutoPlay.bat /Game/Chemin/Niveau explore        autre niveau, exploration seule (niveaux de test)
rem   AutoPlay.bat /Game/ValSerra/Maps/L_Exploration sprite   essai de planche de heros (captures en marche)
rem   Options supplementaires du jeu : variable VS_EXTRA_ARGS (ex. -VSHeroSheet=/Game/ArtLocal/Aren/T_Aren_Walk_48 -VSHeroCell=48)
rem Resultats : Saved\ValSerra\AutoPilot\*.png et autopilot_report.txt. Code de sortie 0 = PASS.
call "%~dp0_Env.bat" || exit /b 1
set "OUT=%PROJ_DIR%Saved\ValSerra\AutoPilot"
set "MAP=%~1"
set "MODE=%~2"
if not defined MODE set "MODE=full"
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
