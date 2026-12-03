@echo off
rem Ouvre l'editeur, execute un script Python d'editeur puis ferme l'editeur.
rem   RunPython.bat Scripts\Unreal\vs_validate.py
rem Le script est enveloppe par Scripts\Unreal\vs_run_and_quit.py (journal + fermeture meme en cas d'erreur).
call "%~dp0_Env.bat" || exit /b 1
if "%~1"=="" (
  echo Usage : RunPython.bat chemin\du\script.py
  exit /b 1
)
set "VS_RUN_SCRIPT=%~f1"
"%UE_EDITOR%" "%PROJ%" %TOOLS_MAP% -ExecutePythonScript="%PROJ_DIR%Scripts\Unreal\vs_run_and_quit.py" -unattended -nosplash
exit /b %ERRORLEVEL%
