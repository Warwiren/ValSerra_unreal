@echo off
rem Compile le module C++ pour l'editeur (Development, Win64).
call "%~dp0_Env.bat" || exit /b 1
call "%UE_BUILD%" ValSerraHD2DEditor Win64 Development -Project="%PROJ%" -WaitMutex -FromMsBuild
if errorlevel 1 (
  echo [ValSerra] ECHEC de compilation. Journal : "%PROJ_DIR%Saved\Logs" et sortie ci-dessus.
  exit /b 1
)
echo [ValSerra] Compilation reussie.
