$ErrorActionPreference = 'Stop'

Set-Location (Split-Path -Parent $PSScriptRoot)

Write-Host 'initializing the submodules...'

$paths = git config -f .gitmodules --get-regexp '^submodule\..*\.path$' |
    ForEach-Object { ($_ -split '\s+', 2)[1] } |
    Where-Object { $_ -like '3rdlibs/*' }

if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

foreach ($path in $paths) {
    Write-Host "initializing $path..."
    git submodule update --init --depth 1 $path
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }
}

Write-Host 'initialize done!'
