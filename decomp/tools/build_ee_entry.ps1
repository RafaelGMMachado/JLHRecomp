# Build de controle só em assembly (nome mantido porque gates e documentos o chamam).
# O antigo asm escrito à parte em decomp\asm\ee continha o jogo inteiro e saiu do git; este script
# agora usa o build relocável com -AsmOnly e compara o ELF inteiro com a referência.
$ErrorActionPreference = 'Stop'
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path

$referenceRoot = $repoRoot
if (-not [string]::IsNullOrWhiteSpace($env:ORQ_MAIN_REPO)) {
    $referenceRoot = (Resolve-Path -LiteralPath $env:ORQ_MAIN_REPO).Path
}
$referenceElf = Join-Path $referenceRoot 'local-data\target\SLUS_213.04'
if (-not (Test-Path -LiteralPath $referenceElf)) {
    throw "ELF de referência ausente: $referenceElf (rode python tools\setup.py --iso <ISO>)"
}
$expectedElfHash = '9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337'
$referenceHash = (Get-FileHash -LiteralPath $referenceElf -Algorithm SHA256).Hash.ToLowerInvariant()
if ($referenceHash -ne $expectedElfHash) {
    throw "ELF de referência não é o alvo fixado. SHA-256 encontrado: $referenceHash"
}

$outputDir = Join-Path $repoRoot 'local-data\build\ee-entry'
$rebuiltElf = Join-Path $outputDir 'SLUS_213.04'
if (Test-Path -LiteralPath $rebuiltElf) { Remove-Item -LiteralPath $rebuiltElf }
& (Join-Path $repoRoot 'decomp\tools\build_relocatable.ps1') -OutDir $outputDir -AsmOnly

$rebuiltElfHash = (Get-FileHash -LiteralPath $rebuiltElf -Algorithm SHA256).Hash.ToLowerInvariant()
Write-Host "SHA-256 ELF reconstruido: $rebuiltElfHash"
$reference = [System.IO.File]::ReadAllBytes($referenceElf)
$reconstructed = [System.IO.File]::ReadAllBytes($rebuiltElf)
$wholeMismatchCount = 0
$wholeFirstMismatches = [System.Collections.Generic.List[string]]::new()
$wholeLength = [Math]::Min($reference.Length, $reconstructed.Length)
for ($i = 0; $i -lt $wholeLength; $i++) {
    if ($reference[$i] -ne $reconstructed[$i]) {
        $wholeMismatchCount++
        if ($wholeFirstMismatches.Count -lt 8) { $wholeFirstMismatches.Add(('0x{0:X8}' -f $i)) }
    }
}
if ($reference.Length -ne $reconstructed.Length -or $wholeMismatchCount -ne 0 -or $rebuiltElfHash -ne $expectedElfHash) {
    throw ("Comparação do ELF inteiro falhou: {0} diferenças; primeiros offsets: {1}; comprimentos ELF={2}, reconstruído={3}." -f $wholeMismatchCount, ($wholeFirstMismatches -join ', '), $reference.Length, $reconstructed.Length)
}
Write-Host ("ELF inteiro aprovado: {0} bytes byte a byte; SHA-256 {1}." -f $reconstructed.Length, $rebuiltElfHash)
Write-Host "ELF reconstruido: $rebuiltElf"
