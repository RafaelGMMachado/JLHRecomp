[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$OutDir,
    [ValidateSet('text', 'textstart', 'data', 'vutext', 'rodata', 'sdata', 'sbss', 'bss', 'end')][string]$Shift,
    # Bytes inseridos no deslocamento: 16 testa o minimo; 2048 preserva todos os alinhamentos originais (.bss = 0x800).
    [ValidateScript({ $_ -gt 0 -and $_ % 16 -eq 0 })][int]$ShiftBytes = 16,
    [switch]$AsmOnly,
    # Padrão: <raiz das ferramentas>\compilers (ver decomp\tools\tool_paths.py).
    [string]$Compilers,
    # Só com -Shift data: endereço (hex) do primeiro objeto de .data que deve se mover (diagnóstico).
    [string]$ShiftAt,
    # Cache de objetos C. Padrão: $env:JLH_C_CACHE; senão $env:ORQ_MAIN_REPO\local-data\cache\c-objects; senão <repo>\local-data\cache\c-objects.
    [string]$CCache,
    [switch]$NoCCache,
    # Compilações C paralelas (padrão do relocatable_c.py: min(8, CPUs)).
    [ValidateRange(1, 64)][int]$CJobs
)

$ErrorActionPreference = 'Stop'
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
. (Join-Path $repoRoot 'decomp\tools\ps2dev-env.ps1')
if (-not $Compilers) { $Compilers = Join-Path $toolRoot 'compilers' }
# O asm não é versionado: tools\setup.py o gera da cópia do jogo da própria pessoa (só se faltar
# ou se as entradas mudarem).
& python (Join-Path $repoRoot 'tools\setup.py') --ensure
if ($LASTEXITCODE -ne 0) { throw "Preparação do asm falhou (python tools\setup.py --iso <ISO>): $LASTEXITCODE" }
$pointerWords = Join-Path $repoRoot 'decomp\config\pointer_words.txt'
$literalWords = Join-Path $repoRoot 'decomp\config\literal_words.txt'
$outPath = [System.IO.Path]::GetFullPath($OutDir)
New-Item -ItemType Directory -Force -Path $outPath | Out-Null
$work = Join-Path $outPath '.work'
New-Item -ItemType Directory -Force -Path $work | Out-Null
$objectRoot = Join-Path $work 'build\asm'
$codeObjectDir = Join-Path $objectRoot 'cod'
$dataObjectDir = Join-Path $objectRoot 'data\cod'
New-Item -ItemType Directory -Force -Path $codeObjectDir, $dataObjectDir | Out-Null

$sectionizedText = Join-Path $work '000000.sectioned.s'
$relocatableText = Join-Path $work '000000.symbolized.s'
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') sectionize --source (Join-Path $repoRoot 'decomp\asm\cod\000000.s') --output $sectionizedText
if ($LASTEXITCODE -ne 0) { throw "Text sectioning failed: $LASTEXITCODE" }
$cObjectDir = Join-Path $work 'build\asm\c'
New-Item -ItemType Directory -Force -Path $cObjectDir | Out-Null
$cArgs = @((Join-Path $repoRoot 'decomp\tools\relocatable_c.py'), '--asm', $sectionizedText, '--c-list', (Join-Path $repoRoot 'decomp\src\functions.tsv'), '--source-root', (Join-Path $repoRoot 'decomp\src'), '--work', $cObjectDir, '--compilers', $Compilers)
if ($AsmOnly) { $cArgs += '--asm-only' }
if (-not $NoCCache) {
    if (-not $CCache) {
        $CCache = if ($env:JLH_C_CACHE) { $env:JLH_C_CACHE }
                  elseif ($env:ORQ_MAIN_REPO) { Join-Path $env:ORQ_MAIN_REPO 'local-data\cache\c-objects' }
                  else { Join-Path $repoRoot 'local-data\cache\c-objects' }
    }
    $cArgs += @('--cache-dir', [System.IO.Path]::GetFullPath($CCache))
}
if ($CJobs) { $cArgs += @('--jobs', $CJobs) }
& python @cArgs
if ($LASTEXITCODE -ne 0) { throw "C candidate preparation failed: $LASTEXITCODE" }
$sectionizedVu = Join-Path $work '29FFE0.sectioned.s'
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') symbolize-code-addresses --source $sectionizedText --output $relocatableText
if ($LASTEXITCODE -ne 0) { throw "Text address symbolization failed: $LASTEXITCODE" }
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') split-vutext --source (Join-Path $repoRoot 'decomp\asm\cod\29FFE0.s') --output $sectionizedVu
$symbolDataDir = Join-Path $work 'data-sources'
New-Item -ItemType Directory -Force -Path $symbolDataDir | Out-Null
Get-ChildItem -LiteralPath (Join-Path $repoRoot 'decomp\asm\data\cod') -Filter '*.s' | ForEach-Object {
    $symbolized = Join-Path $symbolDataDir $_.Name
    & python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') symbolize-words --source $_.FullName --output $symbolized --pointers $pointerWords --literals $literalWords
    if ($LASTEXITCODE -ne 0) { throw "Symbolizing data failed for $($_.Name): $LASTEXITCODE" }
}
$symbolData = Join-Path $symbolDataDir '2A4D00.data.s'
$symbolRodata = Join-Path $symbolDataDir '2C8200.rodata.s'
$symbolGcc = Join-Path $symbolDataDir '2F6C80.gcc_except_table.s'
$symbolSdata = Join-Path $symbolDataDir '2F6D00.sdata.s'
$symbolSbss = Join-Path $symbolDataDir '003FA880.sbss.s'
$symbolBss = Join-Path $symbolDataDir '003FC300.bss.s'
if ($LASTEXITCODE -ne 0) { throw "Separação da área VU falhou: $LASTEXITCODE" }
$sectionizedData = Join-Path $work '2A4D00.data.sectioned.s'
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') sectionize-data --source $symbolData --output $sectionizedData
if ($LASTEXITCODE -ne 0) { throw "Separação dos objetos de dados falhou: $LASTEXITCODE" }
$splitData = Join-Path $work '2A4D00.data.split.s'
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') split-at --source $sectionizedData --output $splitData --address 0x003C81D0 --section .data_pad --flags wa
if ($LASTEXITCODE -ne 0) { throw "Separação do preenchimento de dados falhou: $LASTEXITCODE" }
# Tabelas de saltos de funções em C: as entradas passam a apontar para dentro do código do C.
$jtblRodata = Join-Path $work '2C8200.rodata.jtbl.s'
& python (Join-Path $repoRoot 'decomp\tools\jump_tables.py') --source $symbolRodata --manifest (Join-Path $cObjectDir 'jump_tables.json') --output $jtblRodata
if ($LASTEXITCODE -ne 0) { throw "Reescrita das tabelas de saltos falhou: $LASTEXITCODE" }
$splitRodata = Join-Path $work '2C8200.rodata.split.s'
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') split-at --source $jtblRodata --output $splitRodata --address 0x003F6C10 --section .rodata_pad --flags a
if ($LASTEXITCODE -ne 0) { throw "Separação do preenchimento rodata falhou: $LASTEXITCODE" }
$splitGcc = Join-Path $work '2F6C80.gcc.split.s'
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') split-at --source $symbolGcc --output $splitGcc --address 0x003F6CDC --section .gcc_except_table_pad --flags wa
if ($LASTEXITCODE -ne 0) { throw "Separação do preenchimento de exceções falhou: $LASTEXITCODE" }
$bssSource = $symbolBss
if ($Shift -eq 'bss' -and $ShiftAt) {
    # Diagnostico: o espaco entra dentro do .bss, antes do primeiro objeto em ShiftAt.
    $bssSource = Join-Path $work '003FC300.bss.padded.s'
    & python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') pad-bss --source $symbolBss --output $bssSource --address $ShiftAt --bytes $ShiftBytes
    if ($LASTEXITCODE -ne 0) { throw "Insercao no .bss falhou: $LASTEXITCODE" }
}
$sbssSource = Join-Path $work '003FA880.sbss.trimmed.s'
& python (Join-Path $repoRoot 'decomp\tools\relocatable_link.py') trim-sbss --source $symbolSbss --output $sbssSource
if ($LASTEXITCODE -ne 0) { throw "Ajuste do limite sbss falhou: $LASTEXITCODE" }
$sources = @(
    @{ Source = $relocatableText; Object = 'build\asm\cod\000000.o' },
    @{ Source = $sectionizedVu; Object = 'build\asm\cod\29FFE0.o' }
)
foreach ($source in $sources) {
    $object = Join-Path $work $source.Object
    $sourcePath = if ([System.IO.Path]::IsPathRooted($source.Source)) { $source.Source } else { Join-Path $repoRoot $source.Source }
    & mips64r5900el-ps2-elf-as.exe -march=r5900 -mabi=eabi -I (Join-Path $repoRoot 'decomp\include') -o $object $sourcePath
    if ($LASTEXITCODE -ne 0) { throw "Assembler falhou em $($source.Source): $LASTEXITCODE" }
}

$dataSpecs = @(
    @{ Source = $splitData; Object = '2A4D00.data.o' },
    @{ Source = $splitRodata; Object = '2C8200.rodata.o' },
    @{ Source = $splitGcc; Object = '2F6C80.gcc_except_table.o' },
    @{ Source = $symbolSdata; Object = '2F6D00.sdata.o' },
    @{ Source = $sbssSource; Object = '003FA880.sbss.o' },
    @{ Source = $bssSource; Object = '003FC300.bss.o' }
)
foreach ($spec in $dataSpecs) {
    $sourcePath = if ([System.IO.Path]::IsPathRooted($spec.Source)) { $spec.Source } else { Join-Path $repoRoot (Join-Path 'decomp\asm\data\cod' $spec.Source) }
    $objectPath = Join-Path $dataObjectDir $spec.Object
    & mips64r5900el-ps2-elf-as.exe -march=r5900 -mabi=eabi -I (Join-Path $repoRoot 'decomp\include') -o $objectPath $sourcePath
    if ($LASTEXITCODE -ne 0) { throw "Assembler de dados falhou em $($spec.Source): $LASTEXITCODE" }
}

$linkerScript = Join-Path $work 'SLUS_213.04.ld'
$pythonArgs = @((Join-Path $repoRoot 'decomp\tools\relocatable_link.py'), 'linker', '--output', $linkerScript, '--text-source', $relocatableText, '--data-source', $splitData)
if ($PSBoundParameters.ContainsKey('Shift')) { $pythonArgs += @('--shift', $Shift, '--shift-bytes', $ShiftBytes) }
if ($ShiftAt) { $pythonArgs += @('--shift-at', $ShiftAt) }
& python @pythonArgs
if ($LASTEXITCODE -ne 0) { throw "Preparação do linker falhou: $LASTEXITCODE" }

$linked = Join-Path $work 'SLUS_213.04.linked.elf'
$loadBin = Join-Path $work 'loaded.bin'
$containerSource = Join-Path $work 'elf_container.s'
$containerObject = Join-Path $work 'elf_container.o'
$outputElf = Join-Path $outPath 'SLUS_213.04'
$layoutPath = Join-Path $work 'layout.json'
$linkMap = Join-Path $work 'link.map'
$objects = @(
    'build/asm/cod/000000.o',
    'build/asm/cod/29FFE0.o'
) + @($dataSpecs | ForEach-Object { 'build/asm/data/cod/' + $_.Object })
if (-not $AsmOnly) {
    $objects += @(Get-Content -LiteralPath (Join-Path $repoRoot 'decomp\src\functions.tsv') | ForEach-Object {
        $line = ($_ -split '#', 2)[0].Trim()
        if ($line) { 'build/asm/c/' + (($line -split '\s+')[0]) + '.o' }
    })
}
# Com centenas de objetos C a linha de comando passa do limite do Windows (32767
# caracteres): a lista vai para um arquivo de resposta do ld, na mesma ordem.
$objectList = Join-Path $work 'objects.rsp'
[System.IO.File]::WriteAllLines($objectList, [string[]]$objects)
Push-Location $work
try { & mips64r5900el-ps2-elf-ld.exe -m elf32lr5900 -T $linkerScript -Map $linkMap -o $linked '@objects.rsp' }
finally { Pop-Location }
if ($LASTEXITCODE -ne 0) { throw "Linker falhou: $LASTEXITCODE" }
& mips64r5900el-ps2-elf-objcopy.exe --only-section=.cod -O binary $linked $loadBin
if ($LASTEXITCODE -ne 0) { throw "Extração do segmento carregado falhou: $LASTEXITCODE" }

$nmOutput = & mips64r5900el-ps2-elf-nm.exe -n $linked
if ($LASTEXITCODE -ne 0) { throw "Leitura dos símbolos do linker falhou: $LASTEXITCODE" }
$symbols = @{}
foreach ($line in $nmOutput) {
    if ($line -match '^\s*([0-9a-fA-F]+)\s+\w\s+(\S+)\s*$') { $symbols[$Matches[2]] = [Convert]::ToInt64($Matches[1], 16) }
}
function Get-LinkSymbol([string]$name) {
    if (-not $symbols.ContainsKey($name)) { throw "Símbolo ausente no link: $name" }
    return [long]$symbols[$name]
}
$layout = [ordered]@{
    text_start = (Get-LinkSymbol 'cod_TEXT_START'); text_end = (Get-LinkSymbol 'cod_TEXT_END')
    vutext_start = (Get-LinkSymbol 'cod_VUTEXT_START'); vutext_end = (Get-LinkSymbol 'cod_VUTEXT_END')
    data_start = (Get-LinkSymbol 'cod_DATA_START'); data_end = (Get-LinkSymbol 'cod_DATA_END')
    rodata_start = (Get-LinkSymbol 'cod_RODATA_START'); rodata_end = (Get-LinkSymbol 'cod_RODATA_END')
    except_start = (Get-LinkSymbol 'cod_GCC_EXCEPT_TABLE_START'); except_end = (Get-LinkSymbol 'cod_GCC_EXCEPT_TABLE_END')
    sdata_start = (Get-LinkSymbol 'cod_SDATA_START'); sdata_end = (Get-LinkSymbol 'cod_SDATA_END')
    sbss_start = (Get-LinkSymbol 'cod_SBSS_START'); sbss_end = (Get-LinkSymbol 'cod_SBSS_END')
    bss_start = (Get-LinkSymbol 'cod_BSS_START'); bss_end = (Get-LinkSymbol 'cod_BSS_END')
    entry = (Get-LinkSymbol '_start'); gp = (Get-LinkSymbol '_gp')
    filesz = (Get-Item -LiteralPath $loadBin).Length
    memsz = ((Get-LinkSymbol 'cod_VRAM_END') - (Get-LinkSymbol 'cod_VRAM'))
    base_filesz = ((Get-Item -LiteralPath $loadBin).Length - $(if ($PSBoundParameters.ContainsKey('Shift')) { $ShiftBytes } else { 0 }))
}
if ($PSBoundParameters.ContainsKey('Shift')) { $layout.shift_at = (Get-LinkSymbol '__shift_at') }
$layout | ConvertTo-Json | Set-Content -LiteralPath $layoutPath -Encoding ASCII

$template = Join-Path $repoRoot 'decomp\asm\ee\elf_container.s'
$text = [System.IO.File]::ReadAllText($template)
$oldInclude = '.incbin "local-data/build/ee-entry/entry.bin"'
$newInclude = '.incbin "' + $loadBin.Replace('\', '/') + '"'
if (-not $text.Contains($oldInclude)) { throw 'Não foi possível localizar o ponto do segmento no contêiner ELF.' }
[System.IO.File]::WriteAllText($containerSource, $text.Replace($oldInclude, $newInclude), [System.Text.Encoding]::ASCII)
Push-Location $repoRoot
try {
    & mips64r5900el-ps2-elf-as.exe -o $containerObject $containerSource
    if ($LASTEXITCODE -ne 0) { throw "Assembler do contêiner falhou: $LASTEXITCODE" }
    & mips64r5900el-ps2-elf-objcopy.exe --only-section=.elf_container -O binary $containerObject $outputElf
    if ($LASTEXITCODE -ne 0) { throw "Extração do contêiner ELF falhou: $LASTEXITCODE" }
}
finally { Pop-Location }

$patchArgs = @((Join-Path $repoRoot 'decomp\tools\relocatable_link.py'), 'patch', '--elf', $outputElf, '--layout', $layoutPath)
if ($PSBoundParameters.ContainsKey('Shift')) { $patchArgs += @('--shift-json', (Join-Path $outPath 'shift.json'), '--shift-bytes', $ShiftBytes) }
& python @patchArgs
if ($LASTEXITCODE -ne 0) { throw "Atualização dos metadados ELF falhou: $LASTEXITCODE" }
Write-Host ("Build relocável concluído: {0} bytes; PT_LOAD filesz=0x{1:X}, memsz=0x{2:X}, entry=0x{3:X8}." -f (Get-Item $outputElf).Length, $layout.filesz, $layout.memsz, $layout.entry)
