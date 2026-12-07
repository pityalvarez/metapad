$ErrorActionPreference = 'Stop'

$sourcePath = Join-Path $PSScriptRoot 'metapad.c'
$outputPath = Join-Path $PSScriptRoot 'metapad-dark.c'

if (-not (Test-Path -LiteralPath $sourcePath)) {
    [Console]::Error.WriteLine("ERROR: Cannot find source file: $sourcePath")
    exit 1
}

$source = [System.IO.File]::ReadAllText($sourcePath)
$pattern = '(?m)^[\t ]*extern[\t ]+(?:atol|atoi)[\t ]*\([^\r\n]*\);[\t ]*(?:\r?\n|$)'
$patchedSource = [System.Text.RegularExpressions.Regex]::Replace($source, $pattern, '')

if ($patchedSource -eq $source) {
    [Console]::Error.WriteLine('ERROR: Expected legacy atol/atoi declarations were not found; no generated source was written.')
    exit 1
}

$utf8NoBom = New-Object System.Text.UTF8Encoding($false)
[System.IO.File]::WriteAllText($outputPath, $patchedSource, $utf8NoBom)
Write-Output 'Prepared metapad-dark.c (original metapad.c left unchanged).'
