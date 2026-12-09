<#
    Personne 5 - suite de tests de l'analyse syntaxique.

    ok\    : doit etre ACCEPTE  (code de sortie 0)
    ko\    : doit etre REFUSE   (code de sortie != 0) ET produire au moins un
             diagnostic au format impose :
             File "...", line N, character C: <syntax|lexical> error...

    Usage :
        powershell -ExecutionPolicy Bypass -File .\run_tests.ps1
        powershell -ExecutionPolicy Bypass -File .\run_tests.ps1 -Detail
#>
param(
    [string]$Analyseur = "",
    [switch]$Detail
)

$here = $PSScriptRoot
if ($Analyseur -eq "") { $Analyseur = Join-Path $here "build\analyseur.exe" }

if (-not (Test-Path $Analyseur)) {
    Write-Error "analyseur introuvable : $Analyseur`nLancez d'abord build.ps1"
    exit 1
}
$Analyseur = (Resolve-Path $Analyseur).Path

function Invoke-Analyseur([string]$fichier) {
    # cmd /c evite l'enrobage NativeCommandError de PowerShell 5.1 sur stderr
    $lignes = @(cmd /c "`"$Analyseur`" `"$fichier`" 2>&1")
    return @{ Code = $LASTEXITCODE; Lignes = $lignes }
}

# Le sujet impose le format du diagnostic : on le verifie, pas seulement le
# code de sortie. Un refus sans message correct est un echec.
function Test-FormatDiagnostic($lignes) {
    return [bool]($lignes | Where-Object {
        $_ -match '^File "[^"]*", line [0-9]+, character [0-9]+: '
    })
}

function Get-Diagnostic($lignes) {
    # on veut le message de diagnostic, pas la ligne de verdict
    # on ne retient que les lignes de diagnostic (elles commencent par File "...")
    $d = $lignes | Where-Object { $_ -match '^File "' } | Select-Object -First 1
    if ($null -eq $d) { return "" }
    # on raccourcit : on enleve le chemin du fichier et le doublon "syntax error:"
    $d = $d -replace '^File "[^"]*", ', ''
    $d = $d -replace ': syntax error: syntax error,', ' -> '
    $d = $d -replace ': lexical error:', ' -> lexical:'
    return $d.Trim()
}

$resultats = @()
$nbPass = 0
$nbFail = 0

foreach ($dossier in @("ok", "ko")) {
    $attenduAccepte = ($dossier -eq "ok")
    $chemin = Join-Path $here $dossier
    if (-not (Test-Path $chemin)) { continue }

    foreach ($f in Get-ChildItem -Path $chemin -Filter *.course | Sort-Object Name) {
        $r = Invoke-Analyseur $f.FullName
        $accepte = ($r.Code -eq 0)
        $reussi  = ($accepte -eq $attenduAccepte)
        # un programme refuse doit aussi porter un diagnostic bien forme
        if (-not $attenduAccepte -and -not $accepte -and -not (Test-FormatDiagnostic $r.Lignes)) {
            $reussi = $false
        }
        if ($reussi) { $nbPass++ } else { $nbFail++ }

        $resultats += [PSCustomObject]@{
            Dossier = $dossier
            Fichier = $f.Name
            Attendu = $(if ($attenduAccepte) { "accepte" } else { "refuse" })
            Obtenu  = $(if ($accepte) { "accepte" } else { "refuse" })
            Verdict = $(if ($reussi) { "PASS" } else { "FAIL" })
            Message = (Get-Diagnostic $r.Lignes)
        }

        if ($Detail -and -not $reussi) {
            Write-Host ""
            Write-Host "--- sortie complete de $($f.Name) ---" -ForegroundColor Yellow
            $r.Lignes | ForEach-Object { Write-Host $_ }
        }
    }
}

Write-Host ""
$resultats | Format-Table Dossier, Fichier, Attendu, Obtenu, Verdict -AutoSize

Write-Host "Diagnostics produits par les programmes refuses :" -ForegroundColor Cyan
$resultats | Where-Object { $_.Dossier -eq "ko" } | ForEach-Object {
    Write-Host ("  {0,-42} {1}" -f $_.Fichier, $_.Message)
}

$total = $nbPass + $nbFail
Write-Host ""
if ($nbFail -eq 0) {
    Write-Host "$nbPass / $total tests reussis." -ForegroundColor Green
    exit 0
} else {
    Write-Host "$nbPass / $total tests reussis, $nbFail echec(s)." -ForegroundColor Red
    Write-Host "Relancez avec -Detail pour voir la sortie complete des echecs."
    exit 1
}
