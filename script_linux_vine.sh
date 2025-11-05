#!/bin/bash
echo "Instalando Dev-C++ en Linux usando Wine..."

# Verificar si Wine está instalado
if ! command -v wine &> /dev/null; then
    echo "Instalando Wine..."
    sudo apt update
    sudo apt install wine -y
fi

# Descargar Dev-C++
wget -O devcpp-setup.exe "https://sourceforge.net/projects/orwelldevcpp/files/latest/download"

# Instalar con Wine
echo "Ejecutando instalador con Wine..."
wine devcpp-setup.exe

# Limpiar
rm devcpp-setup.exe

echo "Instalación completada. Ejecuta con: wine ~/.wine/drive_c/Program\ Files/Dev-Cpp/devcpp.exe"