<#
  Last Will To Live by nanidev - support the author: https://ko-fi.com/nanidev
  Packs the mod into build\@LastWillToLive using DayZ Tools' Addon Builder, then signs the PBO.
  Requirements: DayZ Tools (Steam). The signing key must be at %USERPROFILE%\.dayz-keys\LastWillToLive.biprivatekey
  Usage:  .\build.ps1
		  .\build.ps1 -DayZToolsPath "D:\Steam\steamapps\common\DayZ Tools"
#>
param(
	[string]$DayZToolsPath = "C:\Program Files (x86)\Steam\steamapps\common\DayZ Tools"
)

$ErrorActionPreference = "Continue"

$Name = "LastWillToLive"
$repo = $PSScriptRoot
$addonBuilder = Join-Path $DayZToolsPath "Bin\AddonBuilder\AddonBuilder.exe"
$dsSign = Join-Path $DayZToolsPath "Bin\DsUtils\DSSignFile.exe"
$modOut = Join-Path $repo "build\@$Name"
$outDir = Join-Path $modOut "Addons"
$pboPath = Join-Path $outDir "$Name.pbo"
$stageRoot = Join-Path $env:TEMP "LWTL_build"
$stage = Join-Path $stageRoot "src\$Name"
$keyDir = Join-Path $env:USERPROFILE ".dayz-keys"
$privateKey = Join-Path $keyDir "$Name.biprivatekey"
$publicKey = Join-Path $keyDir "$Name.bikey"

if (-not (Test-Path $addonBuilder)) {
	Write-Host "AddonBuilder not found: $addonBuilder" -ForegroundColor Red
	Write-Host "Pass the DayZ Tools folder with -DayZToolsPath." -ForegroundColor Red
	exit 1
}

if (-not (Test-Path $dsSign)) {
	Write-Host "DSSignFile not found: $dsSign" -ForegroundColor Red
	exit 1
}

# Signing key is kept outside the repo. Create it with DSCreateKey.exe if it is missing.
if (-not (Test-Path $privateKey) -or -not (Test-Path $publicKey)) {
	Write-Host "Signing key not found in $keyDir (need $Name.biprivatekey and $Name.bikey)." -ForegroundColor Red
	exit 1
}

# The PBO stays locked while the game client has it loaded
if (Test-Path $pboPath) {
	try {
		$fs = [System.IO.File]::Open($pboPath, 'Open', 'ReadWrite', 'None')
		$fs.Close()
	} catch {
		Write-Host "The PBO is locked. Close the DayZ client and run the build again." -ForegroundColor Red
		exit 1
	}
}

if (Test-Path $stageRoot) { Remove-Item -Recurse -Force $stageRoot }
New-Item -ItemType Directory -Force -Path $stage | Out-Null
New-Item -ItemType Directory -Force -Path $outDir | Out-Null
# A signature only matches the PBO it was made for, so drop old ones before packing
Get-ChildItem $outDir -Filter *.bisign -ErrorAction SilentlyContinue | Remove-Item -Force

Copy-Item (Join-Path $repo "config.cpp") $stage
Copy-Item (Join-Path $repo "scripts") $stage -Recurse
if (Test-Path (Join-Path $repo "textures")) {
	Copy-Item (Join-Path $repo "textures") $stage -Recurse
}

Write-Host "Packing $stage -> $pboPath"
# AddonBuilder writes a harmless breakpad message to stderr, so its output is checked for success instead of the exit code
$output = & $addonBuilder $stage $outDir -prefix=LastWillToLive -packonly -clear 2>&1 | Out-String
$output | Select-String -Pattern 'ERROR|WARNING' | ForEach-Object { Write-Host $_.Line }

if ($output -notmatch 'Build Successful' -or -not (Test-Path $pboPath)) {
	Write-Host "Build FAILED. Full AddonBuilder output:" -ForegroundColor Red
	Write-Host $output
	if (Test-Path $stageRoot) { Remove-Item -Recurse -Force $stageRoot }
	exit 1
}

if (Test-Path $stageRoot) { Remove-Item -Recurse -Force $stageRoot }

# Sign with the mod's private key. Servers and clients only accept signed PBOs when the matching .bikey is installed.
& $dsSign $privateKey $pboPath
if ($LASTEXITCODE -ne 0 -or -not (Get-ChildItem $outDir -Filter "$Name.pbo.*.bisign")) {
	Write-Host "DSSignFile failed to sign $pboPath" -ForegroundColor Red
	exit 1
}

Copy-Item (Join-Path $repo "mod.cpp") $modOut -Force
Copy-Item (Join-Path $repo "meta.cpp") $modOut -Force

$keysOut = Join-Path $modOut "Keys"
New-Item -ItemType Directory -Path $keysOut -Force | Out-Null
Copy-Item $publicKey $keysOut -Force

# Normalize after packing: AddonBuilder can recreate the folder with lowercase casing.
try {
	$addonsDirectory = Get-ChildItem -LiteralPath $modOut -Directory | Where-Object { $_.Name -ieq "Addons" }
	if (!$addonsDirectory) { throw "Addons directory was not produced" }
	if ($addonsDirectory.Name -cne "Addons") {
		$tempAddons = Join-Path $modOut "Addons-case-fix"
		if (Test-Path $tempAddons) { throw "Temporary directory already exists: $tempAddons" }
		Rename-Item -LiteralPath $addonsDirectory.FullName -NewName "Addons-case-fix" -ErrorAction Stop
		Rename-Item -LiteralPath $tempAddons -NewName "Addons" -ErrorAction Stop
	}
	$addonsDirectory = Get-ChildItem -LiteralPath $modOut -Directory | Where-Object { $_.Name -ieq "Addons" }
	if ($addonsDirectory.Name -cne "Addons") { throw "Addons directory casing verification failed" }
} catch {
	Write-Host "Could not finalize Addons directory: $_" -ForegroundColor Red
	exit 1
}

$size = (Get-Item $pboPath).Length
Write-Host "Build successful: $pboPath ($size bytes)" -ForegroundColor Green
exit 0
