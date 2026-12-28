$ErrorActionPreference="Stop"
Push-Location $PSScriptRoot
try {
python -B prepare.py
if($LASTEXITCODE){exit 1}
if(!(Test-Path cats.ico) -or (Get-Item icon.cpp).LastWriteTime -gt (Get-Item cats.ico).LastWriteTime){
 g++ -std=c++20 -O1 -static icon.cpp -o icon.exe
 if($LASTEXITCODE){exit 1}
 ./icon.exe
}
New-Item -ItemType Directory -Force v1.1 | Out-Null
windres app.rc -O coff -o app.o
if($LASTEXITCODE){exit 1}
g++ -std=c++20 -Os -fno-exceptions -fno-rtti -static -s -ffunction-sections -fdata-sections "-Wl,--gc-sections" -mwindows -municode main.cpp app.o -o v1.1/TerraCats.exe -lgdi32 -lshell32 -luser32 -lshcore
exit $LASTEXITCODE
} finally { Pop-Location }
