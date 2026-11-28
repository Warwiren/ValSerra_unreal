@echo off
rem Etape unique : compile, puis ouvre l'editeur et genere textures, materiaux, maillages, niveaux.
rem   Setup.bat          -> genere ce qui manque (conserve les retouches manuelles)
rem   Setup.bat force    -> regenere tout (ECRASE les niveaux retouches a la main)
call "%~dp0_Env.bat" || exit /b 1
call "%~dp0Build.bat" || exit /b 1
if /i "%~1"=="force" (set "VS_FORCE=1") else (set "VS_FORCE=0")
echo [ValSerra] Ouverture de l'editeur et execution de Scripts\Unreal\vs_setup.py (VS_FORCE=%VS_FORCE%)...
echo [ValSerra] Resultats : Saved\ValSerra\setup_log.txt et Saved\ValSerra\validation_report.json
"%UE_EDITOR%" "%PROJ%" -ExecutePythonScript="%PROJ_DIR%Scripts\Unreal\vs_setup.py"
