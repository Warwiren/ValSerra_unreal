@echo off
rem Execute les tests d'automatisation Unreal du projet (filtre ValSerra) sans interface.
call "%~dp0_Env.bat" || exit /b 1
set "REPORT=%PROJ_DIR%Saved\Automation\ValSerra"
"%UE_EDITOR_CMD%" "%PROJ%" %TOOLS_MAP% -ExecCmds="Automation RunTests ValSerra; Quit" -TestExit="Automation Test Queue Empty" -ReportExportPath="%REPORT%" -unattended -nopause -nosplash -log -NullRHI
set "RC=%ERRORLEVEL%"
echo [ValSerra] Code de sortie : %RC%  - rapport : "%REPORT%\index.json"  - journal : "%PROJ_DIR%Saved\Logs\ValSerraHD2D.log"
exit /b %RC%
