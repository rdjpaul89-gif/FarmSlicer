<#
Builds the unsigned Open Print Studio MSIX Store package from an existing install tree.
The package is intentionally NOT signed: the Microsoft Store strips and
re-signs uploads with Microsoft's certificate. For local installs use
Developer Mode loose-layout registration instead:
  ./scripts/msix/build_msix.ps1 -StageOnly
  Add-AppxPackage -Register <staging>\AppxManifest.xml
Requires the Windows SDK (makeappx.exe) unless -StageOnly is used.
#>
param(
    [string]$InstallDir = "build/OrcaSlicer",
    [string]$OutputPath = "build/Open_Print_Studio_Windows_MSIX.msix",
    [ValidateSet("x64", "arm64")]
    [string]$Architecture = "x64",
    [string]$StagingDir = "",
    [switch]$StageOnly,
    [string]$IdentityName = "OrcaSlicer.OrcaSlicer",
    [string]$Publisher = "CN=38F7EA55-C73B-4072-B3B2-C8E0EA15BB82",
    [string]$PublisherDisplayName = "Open Print Studio"
)
$ErrorActionPreference = 'Stop'

$repoRoot = Split-Path (Split-Path $PSScriptRoot -Parent) -Parent

# MSIX version = MAJOR.MINOR.PATCH.0 from the SoftFever_VERSION semver triplet
# (Store requires the revision field to be 0).
$versionContent = Get-Content (Join-Path $repoRoot 'version.inc') -Raw
if ($versionContent -notmatch 'set\(SoftFever_VERSION "(\d+)\.(\d+)\.(\d+)') {
    throw "Could not parse SoftFever_VERSION from version.inc"
}
$msixVersion = "$($Matches[1]).$($Matches[2]).$($Matches[3]).0"
Write-Output "MSIX version: $msixVersion"

if (-not (Test-Path (Join-Path $InstallDir 'orca-slicer.exe'))) {
    throw "orca-slicer.exe not found in '$InstallDir' - build the install tree first"
}

if ([string]::IsNullOrEmpty($StagingDir)) {
    $StagingDir = Join-Path ([System.IO.Path]::GetTempPath()) 'open-print-studio-msix-staging'
}
if (Test-Path $StagingDir) { Remove-Item $StagingDir -Recurse -Force }
New-Item -ItemType Directory -Force $StagingDir | Out-Null

# Regenerate all MSIX tiles from the branded vector master on every package build.
# This prevents stale OrcaSlicer artwork from being carried into a newly branded package.
& (Join-Path $PSScriptRoot 'generate_assets.ps1') -Python 'python'
if ($LASTEXITCODE -ne 0) { throw "Open Print Studio MSIX artwork generation failed (exit code $LASTEXITCODE)" }
$assetNames = @('Square150x150Logo.png', 'Square44x44Logo.png', 'Square44x44Logo.targetsize-44_altform-unplated.png', 'StoreLogo.png')
foreach ($assetName in $assetNames) {
    $assetPath = Join-Path (Join-Path $PSScriptRoot 'assets') $assetName
    if (-not (Test-Path $assetPath) -or (Get-Item $assetPath).Length -eq 0) {
        throw "Required Open Print Studio MSIX asset is missing or empty: $assetPath"
    }
}

Copy-Item -Path (Join-Path $InstallDir '*') -Destination $StagingDir -Recurse
Copy-Item -Path (Join-Path $PSScriptRoot 'assets') -Destination (Join-Path $StagingDir 'Assets') -Recurse

$manifest = Get-Content (Join-Path $PSScriptRoot 'AppxManifest.xml') -Raw
$manifest = $manifest.Replace('@MSIX_VERSION@', $msixVersion)
$manifest = $manifest.Replace('@MSIX_IDENTITY_NAME@', $IdentityName)
$manifest = $manifest.Replace('@MSIX_PUBLISHER@', $Publisher)
$manifest = $manifest.Replace('@MSIX_PUBLISHER_DISPLAY_NAME@', $PublisherDisplayName)
$manifest = $manifest.Replace('@MSIX_ARCH@', $Architecture)

# Validate branding and compatibility before creating the package.
# Keep the established Identity Name and Publisher defaults: changing either
# can break MSIX upgrade continuity and Store/certificate matching.
if ($manifest -match '@MSIX_[A-Z_]+@') { throw 'Unexpanded MSIX manifest token remains' }
[xml]$manifestXml = $manifest
$ns = New-Object System.Xml.XmlNamespaceManager($manifestXml.NameTable)
$ns.AddNamespace('a', 'http://schemas.microsoft.com/appx/manifest/foundation/windows10')
$ns.AddNamespace('uap', 'http://schemas.microsoft.com/appx/manifest/uap/windows10')
$displayName = $manifestXml.SelectSingleNode('/a:Package/a:Properties/a:DisplayName', $ns).InnerText
$appDisplayName = $manifestXml.SelectSingleNode('/a:Package/a:Applications/a:Application/uap:VisualElements', $ns).GetAttribute('DisplayName')
$publisherDisplayName = $manifestXml.SelectSingleNode('/a:Package/a:Properties/a:PublisherDisplayName', $ns).InnerText
if ($displayName -ne 'Open Print Studio' -or $appDisplayName -ne 'Open Print Studio') { throw 'MSIX package and app display names must both be Open Print Studio' }
if ([string]::IsNullOrWhiteSpace($publisherDisplayName)) { throw 'MSIX publisher display name must not be empty' }
if (-not $manifest.Contains('$(KnownFolder:RoamingAppData)\OrcaSlicer') -or
    -not $manifest.Contains('<rescap3:MigrationProgId>Orca.Slicer.1</rescap3:MigrationProgId>') -or
    -not $manifest.Contains('<uap:Protocol Name="orcaslicer" />') -or
    -not $manifest.Contains('<uap:Protocol Name="openprintstudio" />') -or
    -not $manifest.Contains('Alias="open-print-studio.exe"')) {
    throw 'MSIX compatibility declarations for settings, file associations, or legacy protocol links are missing'
}
Set-Content -Path (Join-Path $StagingDir 'AppxManifest.xml') -Value $manifest -Encoding utf8

if ($StageOnly) {
    Write-Output "Staged loose layout at: $StagingDir"
    return
}

# makeappx is a host tool: x64 runners ship only x64, arm64 runners ship arm64.
# Pick the build host's architecture (not the target $Architecture, which only
# affects the manifest ProcessorArchitecture above).
$hostArch = switch ($env:PROCESSOR_ARCHITECTURE) { 'ARM64' { 'arm64' } 'x86' { 'x86' } default { 'x64' } }
$makeappx = Get-ChildItem "${env:ProgramFiles(x86)}\Windows Kits\10\bin\10.*\$hostArch\makeappx.exe" -ErrorAction SilentlyContinue |
    Sort-Object { [version]$_.Directory.Parent.Name } -Descending |
    Select-Object -First 1 -ExpandProperty FullName
if (-not $makeappx) {
    throw "makeappx.exe not found under '${env:ProgramFiles(x86)}\Windows Kits\10\bin\10.*\$hostArch' - install the Windows SDK"
}
Write-Output "Using makeappx: $makeappx"

& $makeappx pack /d $StagingDir /p $OutputPath /o
if ($LASTEXITCODE -ne 0) { throw "makeappx pack failed with exit code $LASTEXITCODE" }
Write-Output "Packed: $OutputPath"
