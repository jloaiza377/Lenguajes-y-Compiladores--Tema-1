# Script de instalación de Dev-C++ para PowerShell
Write-Host "Instalando Dev-C++..." -ForegroundColor Green

# URL de descarga (SourceForge)
$url = "https://sourceforge.net/projects/orwelldevcpp/files/latest/download"
$output = "devcpp-setup.exe"

# Descargar
Invoke-WebRequest -Uri $url -OutFile $output

# Instalar silenciosamente
Write-Host "Ejecutando instalador..." -ForegroundColor Yellow
Start-Process -FilePath $output -ArgumentList "/SILENT", "/NORESTART" -Wait

# Limpiar archivo de instalación
Remove-Item $output

Write-Host "¡Dev-C++ instalado correctamente!" -ForegroundColor Green