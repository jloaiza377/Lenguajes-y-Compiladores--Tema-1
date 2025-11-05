@echo off
echo Instalando Dev-C++...
echo.

:: Descargar Dev-C++
powershell -Command "Invoke-WebRequest -Uri 'https://sourceforge.net/projects/orwelldevcpp/files/latest/download' -OutFile 'devcpp-setup.exe'"

echo Ejecutando instalador...
devcpp-setup.exe /SILENT /NORESTART

echo.
echo ¡Instalación completada!
pause