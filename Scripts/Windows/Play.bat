@echo off
rem Lance le jeu en fenetre autonome (sans packaging), a partir des binaires de l'editeur.
rem   Play.bat                        carte de demarrage (village d'essai si Config\UserEngine.ini local, sinon L_Exploration)
rem   Play.bat /Game/Chemin/Niveau    autre carte, ex. /Game/ValSerra/Maps/L_Exploration
rem   Options d'essai : set VS_EXTRA_ARGS=... (ex. -VSHeroSheet=/Game/ArtLocal/Ilya/T_Ilya_Hero_64 -VSHeroCell=64 -VSHeroPixelCm=3)
call "%~dp0_Env.bat" || exit /b 1
"%UE_EDITOR%" "%PROJ%" %~1 -game -windowed -ResX=1600 -ResY=900 -log %VS_EXTRA_ARGS%
