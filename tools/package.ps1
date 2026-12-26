# Hace dist\NoMansSea-<version>.zip con el formato de paquete de ViceHook, y su huella al lado.
# El instalador de ViceHook no admite nada mas dentro: solo vicemod.json y la carpeta asi.
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
$root = Split-Path $PSScriptRoot
$version = ([IO.File]::ReadAllText("$root\vicemod.json") | ConvertFrom-Json).version
$out = "$root\dist\NoMansSea-$version.zip"
if (Test-Path -LiteralPath $out) { Remove-Item -LiteralPath $out }
$zip = [IO.Compression.ZipFile]::Open($out, 'Create')
try {
    [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip, "$root\vicemod.json", 'vicemod.json')
    [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip, "$root\build\NoMansSea.asi", 'asi/NoMansSea.asi')
} finally { $zip.Dispose() }
$hash = (Get-FileHash -LiteralPath $out -Algorithm SHA256).Hash.ToLower()
[IO.File]::WriteAllText("$out.sha256", "$hash  NoMansSea-$version.zip`n")
Write-Host "Listo: $out"
Write-Host "SHA-256: $hash"
