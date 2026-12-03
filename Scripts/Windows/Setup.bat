@echo off
rem Etape unique : compile, puis ouvre l'editeur et genere textures, materiaux, maillages, niveaux.
rem   Setup.bat          -> genere ce qui manque (conserve les retouches manuelles)
rem   Setup.bat force    -> regenere tout (ECRASE les niveaux retouches a la main)
rem   Setup.bat quit     -> ferme l'editeur a la fin (execution sans surveillance)
rem   Les options se combinent : Setup.bat force quit
call "%~dp0_Env.bat" || exit /b 1
call "%~dp0Build.bat" || exit /b 1
set "VS_FORCE=0"
set "VS_QUIT=0"
for %%A in (%*) do (
  if /i "%%~A"=="force" set "VS_FORCE=1"
  if /i "%%~A"=="quit" set "VS_QUIT=1"
)
echo [ValSerra] Ouverture de l'editeur et execution de Scripts\Unreal\vs_setup.py (VS_FORCE=%VS_FORCE%, VS_QUIT=%VS_QUIT%)...
echo [ValSerra] Resultats : Saved\ValSerra\setup_log.txt et Saved\ValSerra\validation_report.json
"%UE_EDITOR%" "%PROJ%" %TOOLS_MAP% -ExecutePythonScript="%PROJ_DIR%Scripts\Unreal\vs_setup.py" -unattended -nosplash
