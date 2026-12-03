@echo off
rem Ouvre l'editeur et produit des captures 1920x1080 depuis les cadrages des niveaux
rem (Saved\Screenshots\...). A lancer apres Setup.bat.
call "%~dp0_Env.bat" || exit /b 1
"%UE_EDITOR%" "%PROJ%" %TOOLS_MAP% -ExecutePythonScript="%PROJ_DIR%Scripts\Unreal\vs_capture.py"
