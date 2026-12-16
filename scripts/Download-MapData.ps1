[CmdletBinding()]
param(
    [string]$Destination = (Join-Path (Split-Path -Parent $PSScriptRoot) 'map-data'),
    [uri]$Url = 'https://github.com/zhouxuguang/GNXMapEngine/releases/download/map-data-v1/gnx-map-data.zip'
)

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'

function Test-MapData([string]$Directory) {
    foreach ($hemisphere in @('0', '1')) {
        if (-not (Test-Path -LiteralPath (Join-Path $Directory "image/0/$hemisphere/0.jpg") -PathType Leaf) -or
            -not (Test-Path -LiteralPath (Join-Path $Directory "terrain/0/$hemisphere/0.terrain") -PathType Leaf)) {
            return $false
        }
    }
    return $true
}

$Destination = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Destination)
if (Test-Path -LiteralPath $Destination) {
    if (Test-MapData $Destination) {
        Write-Host "Map data already installed at $Destination"
        return
    }
    throw "Destination already exists and is missing root tiles: $Destination. Use a new -Destination or move the existing directory."
}

$parent = Split-Path -Parent $Destination
New-Item -ItemType Directory -Path $parent -Force | Out-Null
$staging = Join-Path $parent ('.map-data-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $staging | Out-Null

try {
    $archive = Join-Path $staging 'gnx-map-data.zip'
    $checksum = Join-Path $staging 'gnx-map-data.zip.sha256'
    Write-Host "Downloading $Url"
    Invoke-WebRequest -UseBasicParsing -Uri "$Url.sha256" -OutFile $checksum
    $expected = ((Get-Content -LiteralPath $checksum -Raw).Trim() -split '\s+')[0]
    if ($expected -notmatch '^[a-fA-F0-9]{64}$') {
        throw 'Invalid SHA-256 file.'
    }
    Invoke-WebRequest -UseBasicParsing -Uri $Url -OutFile $archive
    if ((Get-FileHash -LiteralPath $archive -Algorithm SHA256).Hash -ne $expected) {
        throw 'Map data archive failed SHA-256 verification.'
    }

    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $data = Join-Path $staging 'data'
    [System.IO.Compression.ZipFile]::ExtractToDirectory($archive, $data)
    if (-not (Test-MapData $data)) {
        throw 'Map data archive is missing root tiles.'
    }
    [System.IO.Directory]::Move($data, $Destination)
    Write-Host "Map data installed at $Destination"
}
finally {
    Remove-Item -LiteralPath $staging -Recurse -Force
}
