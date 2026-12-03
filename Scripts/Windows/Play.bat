@echo off
rem Lance le jeu en fenetre autonome (sans packaging), a partir des binaires de l'editeur.
rem   Play.bat                        carte de demarrage (village d'essai si Config\UserEngine.ini local, sinon L_Exploration)
rem   Play.bat /Game/Chemin/Niveau    autre carte, ex. /Game/ValSerra/Maps/L_Exploration
call "%~dp0_Env.bat" || exit /b 1
"%UE_EDITOR%" "%PROJ%" %~1 -game -windowed -ResX=1600 -ResY=900 -log
