@echo off
rem Paquet Windows Development dans Packaged\ (BuildCookRun).
call "%~dp0_Env.bat" || exit /b 1
call "%UE_UAT%" BuildCookRun -project="%PROJ%" -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -archive -archivedirectory="%PROJ_DIR%Packaged" -utf8output -unattended
if errorlevel 1 (
  echo [ValSerra] ECHEC du packaging. Voir la sortie ci-dessus et "%UE_ROOT%\Engine\Programs\AutomationTool\Saved\Logs".
  exit /b 1
)
echo [ValSerra] Paquet : "%PROJ_DIR%Packaged\Windows\ValSerraHD2D.exe"
