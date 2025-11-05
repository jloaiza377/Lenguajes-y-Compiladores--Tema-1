@echo off
echo Descargando Dev-C++ Portable...

:: Crear directorio
mkdir Dev-CPP-Portable
cd Dev-CPP-Portable

:: Descargar versión portable
powershell -Command "Invoke-WebRequest -Uri 'https://sourceforge.net/projects/orwelldevcpp/files/Portable%20Releases/Dev-Cpp%205.11%20TDM-GCC%204.9.2%20Portable.7z/download' -OutFile 'devcpp-portable.7z'"

echo Instala 7-Zip y extrae manualmente los archivos.
echo.
pause