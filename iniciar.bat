@echo off
setlocal
rem Abre ciudad.exe con las DLL de la carpeta terceros en el PATH.
rem Solo cambia el PATH de esta sesion; no modifica la configuracion de Windows.
set "PATH=%~dp0terceros\SDL2_bgi-3.0.4\bin\MSYS2;%~dp0terceros\SDL2-2.32.10\x86_64-w64-mingw32\bin;%PATH%"

if exist "%~dp0ciudad.exe" (
    "%~dp0ciudad.exe"
) else if exist "%~dp0bin\Debug\ciudad.exe" (
    "%~dp0bin\Debug\ciudad.exe"
) else if exist "%~dp0bin\Release\ciudad.exe" (
    "%~dp0bin\Release\ciudad.exe"
) else (
    echo No se encontro ciudad.exe.
    echo Compila primero el proyecto con Code::Blocks o con el comando del README.
    pause
)
