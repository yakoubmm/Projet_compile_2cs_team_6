<#
    Personne 5 - construction de l'analyseur syntaxique (Bison + Flex).

    Ce script ne modifie AUCUN fichier de src/Syntaxic : la grammaire
    syntax.y et le lexique lexic.l sont lus, et tout ce qui est genere
    (syntax.tab.c, syntax.tab.h, lex.yy.c, analyseur.exe) est ecrit
    dans le sous-dossier .\build\.

    Prerequis : win_flex_bison extrait dans C:\winflexbison
                (https://github.com/lexxmark/winflexbison/releases)
                et gcc dans le PATH.

    Usage :
        powershell -ExecutionPolicy Bypass -File .\build.ps1
        powershell -ExecutionPolicy Bypass -File .\build.ps1 -Bison "D:\wfb\win_bison.exe"
#>
param(
    [string]$Bison = "C:\winflexbison\win_bison.exe",
    [string]$Flex  = "C:\winflexbison\win_flex.exe",
    [string]$Cc    = "gcc"
)

$here = $PSScriptRoot
$src  = Join-Path $here "..\..\src\Syntaxic"

if (-not (Test-Path $src)) { Write-Error "dossier introuvable : $src"; exit 1 }
$src = (Resolve-Path $src).Path

$grammaire = Join-Path $src "syntax.y"
$lexique   = Join-Path $src "lexic.l"
foreach ($f in @($grammaire, $lexique)) {
    if (-not (Test-Path $f)) { Write-Error "fichier introuvable : $f"; exit 1 }
}

if (-not (Test-Path $Bison)) {
    Write-Error "win_bison introuvable : $Bison`nTelechargez win_flex_bison et extrayez-le dans C:\winflexbison"
    exit 1
}
if (-not (Test-Path $Flex)) {
    Write-Error "win_flex introuvable : $Flex"
    exit 1
}

$build = Join-Path $here "build"
New-Item -ItemType Directory -Force -Path $build | Out-Null

Push-Location $build
try {
    Write-Host ""
    Write-Host "[1/3] bison  : generation de l'analyseur et de la table" -ForegroundColor Cyan
    Write-Host "      (lisez attentivement les avertissements : conflits shift/reduce ?)"
    & $Bison -Wall -Wcounterexamples -d -o syntax.tab.c $grammaire
    if ($LASTEXITCODE -ne 0) { Write-Error "bison a echoue (code $LASTEXITCODE)"; exit 1 }

    Write-Host ""
    Write-Host "[2/3] flex   : generation du scanner" -ForegroundColor Cyan
    & $Flex -o lex.yy.c $lexique
    if ($LASTEXITCODE -ne 0) { Write-Error "flex a echoue (code $LASTEXITCODE)"; exit 1 }

    Write-Host ""
    Write-Host "[3/3] gcc    : compilation de analyseur.exe" -ForegroundColor Cyan
    & $Cc -Wall -Wextra -std=c11 syntax.tab.c lex.yy.c -o analyseur.exe
    if ($LASTEXITCODE -ne 0) { Write-Error "gcc a echoue (code $LASTEXITCODE)"; exit 1 }

    Write-Host ""
    Write-Host "OK -> $build\analyseur.exe" -ForegroundColor Green
    Write-Host "Lancez ensuite : powershell -ExecutionPolicy Bypass -File .\run_tests.ps1"
    Write-Host ""
}
finally {
    Pop-Location
}
