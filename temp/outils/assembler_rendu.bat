@echo off
rem ======================================================================
rem assembler_rendu.bat - Binairo 2026, ME-213 - fiche E1
rem Cree le dossier de rendu Pedelaborde_MugnierDeAlmeida_Pical a la racine
rem du projet, avec les VIs, OCR.exe, les fichiers .m et le projet C.
rem
rem Utilisation (cmd ouvert dans temp\outils) :
rem   assembler_rendu.bat                      VIs pris dans le dossier labview
rem   assembler_rendu.bat C:\...\Binairo_LV2025 VIs convertis par la fiche L13
rem ======================================================================
setlocal
for %%i in ("%~dp0..\..") do set "RACINE=%%~fi"
set "VIS=%~1"
if "%VIS%"=="" set "VIS=%RACINE%\labview"
set "DEST=%RACINE%\Pedelaborde_MugnierDeAlmeida_Pical"
set "EXE=%RACINE%\c\x64\Release\OCR.exe"

if exist "%DEST%" (
  echo ERREUR : le dossier existe deja : %DEST%
  echo Renomme-le ou supprime-le, puis relance.
  exit /b 1
)
if not exist "%EXE%" (
  echo ERREUR : OCR.exe introuvable : %EXE%
  echo Fais d'abord la fiche C8 : ouvrir c\OCR.sln puis Build Solution.
  exit /b 1
)
if not exist "%VIS%\BinairoSolver.vi" (
  echo ERREUR : BinairoSolver.vi introuvable dans %VIS%
  exit /b 1
)

mkdir "%DEST%"
mkdir "%DEST%\OCR"
mkdir "%DEST%\Resultats"
copy /y "%VIS%\*.vi" "%DEST%\" >nul
copy /y "%VIS%\*.ctl" "%DEST%\" >nul
copy /y "%VIS%\*.lvproj" "%DEST%\" >nul
copy /y "%EXE%" "%DEST%\" >nul
copy /y "%RACINE%\matlab\*.m" "%DEST%\" >nul
for %%f in (main.c reconnaissance.c reconnaissance.h FontRasterized_0_1.h OCR.sln OCR.vcxproj OCR.vcxproj.filters) do copy /y "%RACINE%\c\%%f" "%DEST%\OCR\" >nul

echo.
echo Dossier cree : %DEST%
echo.
set /a NVI=0
for %%f in ("%DEST%\*.vi") do set /a NVI+=1
set /a NCTL=0
for %%f in ("%DEST%\*.ctl") do set /a NCTL+=1
set /a NM=0
for %%f in ("%DEST%\*.m") do set /a NM+=1
set /a NC=0
for %%f in ("%DEST%\OCR\*") do set /a NC+=1
echo   VIs : %NVI% (attendu 17)   .ctl : %NCTL% (attendu 4)   .m : %NM% (attendu 2)   dossier OCR : %NC% fichiers (attendu 7)
if not exist "%DEST%\Binairo.lvproj" echo   ATTENTION : Binairo.lvproj manque
if not exist "%DEST%\OCR.exe" echo   ATTENTION : OCR.exe manque
echo   A AJOUTER a la fin (fiche E2) : Documentation_projet.pdf et le dossier Transcripts_IA
echo.
echo Le sous-dossier Resultats recevra les fichiers generes des tests T1, T2, T4 a T7 et T19.
exit /b 0
