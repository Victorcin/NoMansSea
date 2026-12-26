# Escribe build\version.h con la version de vicemod.json.
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$version = ([IO.File]::ReadAllText("$root\vicemod.json") | ConvertFrom-Json).version
if ($version -notmatch '^\d+\.\d+\.\d+$') { throw "La version de vicemod.json tiene que ser como 1.0.0, y es '$version'" }
[IO.File]::WriteAllText("$root\build\version.h", "#define NMS_VERSION `"$version`"`n#define NMS_NUMBERS $($version.Replace('.', ',')),0`n")
