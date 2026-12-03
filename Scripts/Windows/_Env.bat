@echo off
rem ---------------------------------------------------------------------------
rem Localise Unreal Engine 5.6 et le projet. Surcharger avec : set UE_ROOT=D:\Epic\UE_5.6
rem ---------------------------------------------------------------------------
set "PROJ_DIR=%~dp0..\..\"
for %%I in ("%PROJ_DIR%") do set "PROJ_DIR=%%~fI"
set "PROJ=%PROJ_DIR%ValSerraHD2D.uproject"
rem Carte d'ouverture des outils (tests, scripts) : celle du depot, quelle que soit la carte de demarrage locale (Config\UserEngine.ini).
set "TOOLS_MAP="
if exist "%PROJ_DIR%Content\ValSerra\Maps\L_Exploration.umap" set "TOOLS_MAP=/Game/ValSerra/Maps/L_Exploration"

if not defined UE_VERSION set "UE_VERSION=5.6"
if defined UE_ROOT goto :check
for /f "tokens=2*" %%A in ('reg query "HKLM\SOFTWARE\EpicGames\Unreal Engine\%UE_VERSION%" /v InstalledDirectory 2^>nul') do set "UE_ROOT=%%B"
if not defined UE_ROOT set "UE_ROOT=C:\Program Files\Epic Games\UE_%UE_VERSION%"

:check
set "UE_EDITOR=%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor.exe"
set "UE_EDITOR_CMD=%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
set "UE_BUILD=%UE_ROOT%\Engine\Build\BatchFiles\Build.bat"
set "UE_UAT=%UE_ROOT%\Engine\Build\BatchFiles\RunUAT.bat"
if not exist "%UE_EDITOR%" (
  echo [ValSerra] Unreal Engine %UE_VERSION% introuvable dans "%UE_ROOT%".
  echo [ValSerra] Definir UE_ROOT, par exemple : set UE_ROOT=D:\Epic Games\UE_5.6
  exit /b 1
)
echo [ValSerra] Moteur : %UE_ROOT%
echo [ValSerra] Projet : %PROJ%
exit /b 0
