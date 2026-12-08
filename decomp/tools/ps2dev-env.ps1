# Raiz das ferramentas: $env:JLH_TOOLS, local-data\setup.json ou o padrão (ver decomp\tools\tool_paths.py).
$toolRoot = & python (Join-Path $PSScriptRoot 'tool_paths.py')
if ($LASTEXITCODE -ne 0 -or -not $toolRoot) { throw "Não foi possível resolver a raiz das ferramentas." }
$ps2dev = Join-Path $toolRoot 'ps2dev'
$runtime = Join-Path $toolRoot 'runtime32'

if (-not (Test-Path -LiteralPath $ps2dev)) {
    throw "PS2DEV não encontrado em $ps2dev (defina JLH_TOOLS; ver docs/SETUP.md)"
}
if (-not (Test-Path -LiteralPath $runtime)) {
    throw "Runtime MINGW32 não encontrado em $runtime (ver docs/SETUP.md)"
}

$env:PS2DEV = $ps2dev
$env:PS2SDK = Join-Path $ps2dev 'ps2sdk'
$env:GSKIT = Join-Path $ps2dev 'gsKit'
$binDirs = @(
    (Join-Path $ps2dev 'ee\bin'),
    (Join-Path $ps2dev 'iop\bin'),
    (Join-Path $ps2dev 'dvp\bin'),
    (Join-Path $env:PS2SDK 'bin'),
    $runtime
)
$env:PATH = (($binDirs + $env:PATH) -join ';')
Write-Host "Ambiente PS2DEV preparado. Use o prefixo EE ou IOP conforme o alvo."
