@echo off
rem Compila NoMansSea.asi, pasa sus pruebas y deja en dist\ el zip para repartir, con su huella.
rem Necesita Visual Studio 2022 o sus Build Tools, con C++.
rem   build.cmd                     compila y empaqueta
rem   build.cmd "C:\ruta\mods"      ademas lo instala en esa carpeta
rem   set GAME_EXE=C:\ruta\juego.exe   antes, para comprobar tambien el ejecutable del juego
setlocal
set "HERE=%~dp0"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VS="
if exist "%VSWHERE%" for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -property installationPath`) do set "VS=%%i"
if not defined VS echo No encuentro Visual Studio 2022 ni sus Build Tools. & exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1 || (echo No puedo preparar el compilador de "%VS%". & exit /b 1)
if not exist "%HERE%build" mkdir "%HERE%build"
if not exist "%HERE%dist" mkdir "%HERE%dist"
cd /d "%HERE%build" || exit /b 1

rem La version se escribe solo en vicemod.json; de ahi sale para el codigo y para el nombre del zip.
powershell -NoProfile -ExecutionPolicy Bypass -File ..\tools\version.ps1 || exit /b 1
cl /nologo /std:c++17 /MT /EHsc /O2 /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS ..\tests\nms_test.cpp /Fe:nms_test.exe || exit /b 1
if defined GAME_EXE (.\nms_test.exe "%GAME_EXE%") else (.\nms_test.exe)
if errorlevel 1 exit /b 1
rc /nologo /i . /fo nms.res ..\nms.rc || exit /b 1
cl /nologo /LD /std:c++17 /MT /EHsc /O2 /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS /I . ..\nms.cpp nms.res /Fe:NoMansSea.asi || exit /b 1
cl /nologo /std:c++17 /MT /EHsc /O2 /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS ..\tests\host_test.cpp /Fe:host_test.exe || exit /b 1
.\host_test.exe .\NoMansSea.asi || exit /b 1
powershell -NoProfile -ExecutionPolicy Bypass -File ..\tools\package.ps1 || exit /b 1
if "%~1"=="" exit /b 0
if not exist "%~1" mkdir "%~1"
copy /y NoMansSea.asi "%~1" >nul || exit /b 1
echo Instalado en "%~1"
