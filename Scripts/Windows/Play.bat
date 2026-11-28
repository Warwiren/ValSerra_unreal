@echo off
rem Lance le jeu en fenetre autonome (sans packaging), a partir des binaires de l'editeur.
call "%~dp0_Env.bat" || exit /b 1
"%UE_EDITOR%" "%PROJ%" -game -windowed -ResX=1600 -ResY=900 -log
