# Installs the toolchain into .toolchain/ from pinned downloads, saves the game's path and configures the build:
#
#   tools\bootstrap.cmd "C:\Program Files\GOG Galaxy\Games\The Guild Gold"
#
# What each part is, where it comes from and why: README.md, Toolchain. Every download and every installed file the
# build reads is checked against the sha256 below. Re-running is cheap: a part already installed with the same pins
# is skipped (-Force reinstalls all), and without a path the saved one is kept (asked for when there is none).
# Keep this file ASCII: Windows PowerShell 5.1 reads BOM-less files as ANSI.

param(
  [string]$GameDir,  # the game install (its folder holds GildeGold.exe, GildeGold_TL.exe, server\server.dll)
  [switch]$Force     # reinstall every part even when it is present
)

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'

$repo = Split-Path -Parent $PSScriptRoot
$tc = Join-Path $repo '.toolchain'
$dl = Join-Path $tc 'dl'
$tmpRoot = Join-Path $tc '.tmp'
New-Item -ItemType Directory -Force $tc, $dl | Out-Null

# ---- pins -----------------------------------------------------------------------------------------------------
# name: url, size, sha256 (the download)
$downloads = @{
  '7zr'      = @('https://github.com/ip7z/7zip/releases/download/26.06/7zr.exe', 600064,
                 'e80db2dad715a6c5adabe292d31ed54e11f4e9b99ca349827b50573b175891bc')
  '7zextra'  = @('https://github.com/ip7z/7zip/releases/download/26.06/7z2606-extra.7z', 1758340,
                 '396c180f12d2247c24b0b1fcd482c6fc2a2700f61211ffede1061dd971f5e104')
  'cmake'    = @('https://github.com/Kitware/CMake/releases/download/v4.4.3/cmake-4.4.3-windows-x86_64.zip', 54408599,
                 '4d52ebab7193a698651639ed80d8d04fd903358843572cf44c7fd234cb7c26ab')
  'ninja'    = @('https://github.com/ninja-build/ninja/releases/download/v1.13.2/ninja-win.zip', 291570,
                 '07fc8261b42b20e71d1720b39068c2e14ffcee6396b76fb7a795fb460b78dc65')
  # the VC6 install (SP6) the toolchain starts from: github.com/itsmattkc/MSVC600 at its only commit
  'msvc600'  = @('https://github.com/itsmattkc/MSVC600/archive/001c4bafdcf2ef4b474d693acccd35a91e848f40.zip', 47194592,
                 'd0ee1f6dcef7db3ad703120d9fb4fad49ebca28f44372e40550348b1c00ca583')
  # Visual Studio 6.0 Service Pack 5 (archive.org item vcpp5 holds it too; Microsoft-signed)
  'vs6sp5'   = @('https://archive.org/download/vs6sp5/vs6sp5.exe', 136410832,
                 '10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604')
  # the Visual C++ 6.0 Processor Pack (C2.DLL 13.00.9044)
  'vcpp5'    = @('https://archive.org/download/vcpp5/vcpp5.exe', 1180896,
                 '96817df1bb0cb58e5b1d0fbcc5b993a63548182add1fbff66365401203ecfb6c')
  'dx61'     = @('https://archive.org/download/dx61sdkimage/dx61sdkimage.exe', 75224112,
                 '4ce3b6737683cb2ee4a59edd1fbc25f73691acdaa3d5b80d7135d2c0b5dd39b1')
  'dx7a'     = @('https://archive.org/download/dx7adxf/dx7adxf.exe', 128089312,
                 'c0b2bb400322a12e66d0c724825be7146583315fc08e54f3a287cfb30c363540')
  'dx81'     = @('https://archive.org/download/dx81sdk_full/dx81sdk_full.exe', 173778784,
                 '73f6791e0ae7f8a1d74f71d8ebe517a79c0cbf03fd344424696fd7a3816d2d02')
}
$psdkUrl = 'https://download.microsoft.com/download/platformsdk/sdk/update/win98mexp/en-us/3672.1/FULL/PSDK-FULL.{0}.cab'
$psdkParts = @(  # parts 1..6 of the 20 hold setup\CoreSDK-common.2.0.cab, the x86 libraries
  'e32654e5b3d217df897a23d631cb6917356575e212139f296b3e6fa77d13d46e',
  'c17bddff306c61a654d0d5db7d25d129f382fbb7497af6e3ac475ab29fcfc67d',
  '60d4a5bf45e5d8d7fc92f77fe322906cb6221324bd0bcaa64cf8b3690a95bc58',
  'c7b89559e40f0ad6287a380acd2b7474230ba24965cf2a4bba32b7cc67dfbb57',
  '088289bad48d39472d0017e19647c123c1821ee128e978fec2aa7596c1950e34',
  'b8ba1e9f89a5e6fb3e1f9e38d62fd0105871f3a47f13c64d89372fe7d5bab7c9')

# the game's originals (decompanion.toml [[target]] sha256) and the Mss32.dll mss32.lib is made from
$gameFiles = [ordered]@{
  'GildeGold.exe'     = 'd6f20fda136cd7ced612b96094e527a137f129543753f0fec0e357f6aecb3074'
  'server\server.dll' = 'b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06'
  'GildeGold_TL.exe'  = 'cd40c06ee82db8e240a32d50f24481dfa980594a6faebd5c55989ef08cb2f6d0'
  'Mss32.dll'         = '2a515199cc7a2e1ccd8d756efdaab07cedd5c3052309ef1c7499c2560e2097bd'
}

# ---- helpers --------------------------------------------------------------------------------------------------
# .NET instead of Get-FileHash: Windows PowerShell started from pwsh 7 inherits a PSModulePath that hides it.
function Get-Sha256([string]$Path) {
  $sha = [System.Security.Cryptography.SHA256]::Create()
  $fs = [System.IO.File]::OpenRead($Path)
  try { return -join ($sha.ComputeHash($fs) | ForEach-Object { $_.ToString('x2') }) } finally { $fs.Dispose(); $sha.Dispose() }
}

function Assert-Sha256([string]$Path, [string]$Expected) {
  if (-not (Test-Path -PathType Leaf $Path)) { throw "missing: $Path" }
  $got = Get-Sha256 $Path
  if ($got -ne $Expected) { throw "SHA-256 mismatch: $Path (got $got, expected $Expected)" }
}

# a file into .toolchain/dl/<dir>/<name>, unless it is there with the right hash
function Get-Download([string]$Dir, [string]$Url, [long]$Size, [string]$Sha256) {
  $d = Join-Path $dl $Dir
  New-Item -ItemType Directory -Force $d | Out-Null
  $path = Join-Path $d ($Url.Split('/')[-1])
  if ((Test-Path $path) -and (Get-Item $path).Length -eq $Size -and (Get-Sha256 $path) -eq $Sha256) { return $path }
  Write-Host "  download $Url"
  & curl.exe -fsSL --retry 3 -A 'Mozilla/5.0' -o "$path.part" $Url
  if ($LASTEXITCODE -ne 0) { throw "download failed: $Url" }
  Move-Item -Force "$path.part" $path
  Assert-Sha256 $path $Sha256
  return $path
}

function Get-Pinned([string]$Name) {
  $p = $downloads[$Name]
  return Get-Download $Name $p[0] $p[1] $p[2]
}

# a fresh, empty scratch folder under .toolchain/.tmp
function New-Scratch([string]$Name) {
  $d = Join-Path $tmpRoot $Name
  if (Test-Path $d) { Remove-Item -Recurse -Force $d }
  New-Item -ItemType Directory -Force $d | Out-Null
  return $d
}

$sevenZip = Join-Path $tc '7zip\x64\7za.exe'

# a native program's output (stdout and stderr) and exit code. Windows PowerShell 5.1 turns a native program's
# stderr line into an error record, which 'Stop' would make fatal: the exit code decides here.
function Invoke-Native([string]$Exe, [string[]]$Arguments) {
  $eap = $ErrorActionPreference
  $ErrorActionPreference = 'Continue'
  try { $log = & $Exe @Arguments 2>&1 | ForEach-Object { "$_" } } finally { $ErrorActionPreference = $eap }
  return @{ Code = $LASTEXITCODE; Log = ($log -join "`n") }
}

# 7-Zip: `e` (flat) or `x` (with folders) of the named members (all without), in the archive's folder (cab chains).
# The PSDK's cab chain is only downloaded as far as the libraries go (parts 1..6 of 20): 7-Zip then reports the
# missing volumes and fails, so for named members the files decide (each is checked by sha256 afterwards).
function Expand-Archive7([string]$Mode, [string]$Archive, [string]$Out, [string[]]$Members = @()) {
  New-Item -ItemType Directory -Force $Out | Out-Null
  Push-Location (Split-Path -Parent $Archive)
  try {
    $r = Invoke-Native $sevenZip (@($Mode, '-y', "-o$Out", $Archive) + $Members)
  } finally { Pop-Location }
  if ($r.Code -eq 0) { return }
  $wild = @($Members | Where-Object { $_ -match '[*?]' })
  if ($Members.Count -and -not $wild.Count) {
    $missing = @($Members | Where-Object {
      $rel = if ($Mode -eq 'e') { $_.Split('\')[-1] } else { $_ }
      -not (Test-Path -PathType Leaf (Join-Path $Out $rel)) })
    if (-not $missing.Count) { return }
  }
  throw "7-Zip failed on ${Archive}:`n$($r.Log)"
}

# a part of .toolchain: skipped when its stamp holds the same key (the pins it was made from), else made again
function Install-Part([string]$Name, [string]$Key, [scriptblock]$Body) {
  $dest = Join-Path $tc $Name
  $stamp = Join-Path $dest '.stamp'
  if (-not $Force -and (Test-Path $stamp) -and ((Get-Content $stamp -Raw).Trim() -eq $Key)) {
    Write-Host "${Name}: installed"
    return
  }
  Write-Host "${Name}: installing"
  if (Test-Path $dest) { Remove-Item -Recurse -Force $dest }
  New-Item -ItemType Directory -Force $dest | Out-Null
  & $Body $dest
  [System.IO.File]::WriteAllText($stamp, $Key)
  Write-Host "${Name}: done"
}

function Copy-Checked([string]$From, [string]$To, [string]$Sha256) {
  Assert-Sha256 $From $Sha256
  New-Item -ItemType Directory -Force (Split-Path -Parent $To) | Out-Null
  Copy-Item -Force $From $To
}

# runs a VC6 tool (CL, LINK, LIB) of .toolchain/msvc6 in $Dir with VC6's PATH, INCLUDE and LIB
function Invoke-Vc6([string]$Dir, [string]$Tool, [string[]]$Arguments, [hashtable]$Extra = @{}) {
  $vc6 = Join-Path $tc 'msvc6'
  $saved = @{}
  $vars = @{ PATH = "$vc6\VC98\Bin;$vc6\Common\MSDev98\Bin;$env:SystemRoot\System32"; INCLUDE = "$vc6\VC98\Include";
             LIB = "$vc6\VC98\Lib"; LNKCRT_TIME = $null; CL = $null; _CL_ = $null }
  foreach ($k in $Extra.Keys) { $vars[$k] = $Extra[$k] }
  foreach ($k in $vars.Keys) { $saved[$k] = [Environment]::GetEnvironmentVariable($k, 'Process') }
  Push-Location $Dir
  try {
    foreach ($k in $vars.Keys) { [Environment]::SetEnvironmentVariable($k, $vars[$k], 'Process') }
    $r = Invoke-Native "$vc6\VC98\Bin\$Tool" $Arguments
    if ($r.Code -ne 0) { throw "$Tool failed in ${Dir}:`n$($r.Log)" }
    return ($r.Log -split "`n")
  } finally {
    foreach ($k in $saved.Keys) { [Environment]::SetEnvironmentVariable($k, $saved[$k], 'Process') }
    Pop-Location
  }
}

# a PE file's offset of an RVA
function Get-FileOffset([byte[]]$Data, [int]$Rva) {
  $pe = [BitConverter]::ToInt32($Data, 0x3c)
  $nsec = [BitConverter]::ToUInt16($Data, $pe + 6)
  $sec = $pe + 24 + [BitConverter]::ToUInt16($Data, $pe + 20)
  for ($i = 0; $i -lt $nsec; $i++) {
    $s = $sec + 40 * $i
    $vsize = [BitConverter]::ToInt32($Data, $s + 8); $va = [BitConverter]::ToInt32($Data, $s + 12)
    $rsize = [BitConverter]::ToInt32($Data, $s + 16); $raw = [BitConverter]::ToInt32($Data, $s + 20)
    if ($Rva -ge $va -and $Rva -lt $va + [Math]::Max($vsize, $rsize)) { return $Rva - $va + $raw }
  }
  throw "RVA 0x$($Rva.ToString('x')) in no section"
}

# the time stamps of a DLL zeroed (file header, export directory): LINK 6 has no option for a reproducible DLL
function Clear-PeTimestamps([string]$Path) {
  $d = [System.IO.File]::ReadAllBytes($Path)
  $pe = [BitConverter]::ToInt32($d, 0x3c)
  [Array]::Clear($d, $pe + 8, 4)
  $exportRva = [BitConverter]::ToInt32($d, $pe + 24 + 96)
  if ($exportRva) { [Array]::Clear($d, (Get-FileOffset $d $exportRva) + 4, 4) }
  [System.IO.File]::WriteAllBytes($Path, $d)
}

# the export names of a DLL in its name table's order (LINK /DUMP /EXPORTS)
function Get-ExportNames([string]$Dll) {
  $out = Invoke-Vc6 (Split-Path -Parent $Dll) 'LINK.EXE' @('/DUMP', '/EXPORTS', $Dll)
  $names = @()
  foreach ($line in $out) {
    if ("$line" -match '^\s+\d+\s+[0-9A-F]+\s+[0-9A-F]{8}\s+(\S+)$') { $names += $Matches[1] }
  }
  return ,$names
}

# ---- the game install -------------------------------------------------------------------------------------------
$saved = Join-Path $tc 'game-dir'
if (-not $GameDir -and (Test-Path $saved)) {
  $GameDir = (Get-Content $saved -Raw).Trim()
} elseif (-not $GameDir) {
  $GameDir = Read-Host 'Path to The Guild Gold install'
}
$GameDir = $GameDir.Trim().Trim('"')
if (-not $GameDir -or -not (Test-Path -PathType Container $GameDir)) { throw "no such folder: $GameDir" }
$GameDir = ((Resolve-Path $GameDir).Path -replace '\\', '/').TrimEnd('/')
foreach ($f in $gameFiles.Keys) {
  $p = Join-Path $GameDir $f
  if (-not (Test-Path -PathType Leaf $p)) { throw "not a The Guild Gold install (no $f): $GameDir" }
  $got = Get-Sha256 $p
  if ($got -ne $gameFiles[$f]) { throw "$p is not the version this project matches (sha256 $got, expected $($gameFiles[$f]))" }
}
# UTF-8 without BOM (Set-Content -Encoding utf8 writes one in Windows PowerShell 5.1)
[System.IO.File]::WriteAllText($saved, $GameDir)
Write-Host "game: $GameDir"

# dcp reads the game's path from decompanion.local.toml ([paths] game); written here unless it is someone else's
$local = Join-Path $repo 'decompanion.local.toml'
$marker = '# written by tools/bootstrap.ps1'
if (-not (Test-Path $local) -or (Get-Content $local -TotalCount 1) -eq $marker) {
  [System.IO.File]::WriteAllText($local, "$marker`n[paths]`ngame = `"$GameDir`"`n")
} else {
  Write-Host "decompanion.local.toml is not the bootstrap's: check that its [paths] game is $GameDir"
}

# ---- 7-Zip, CMake, Ninja ------------------------------------------------------------------------------------------
Install-Part '7zip' $downloads['7zextra'][2] {
  param($dest)
  $sevenZr = Get-Pinned '7zr'
  $extra = Get-Pinned '7zextra'
  $r = Invoke-Native $sevenZr @('x', '-y', "-o$dest", $extra)
  if ($r.Code -ne 0 -or -not (Test-Path $sevenZip)) { throw "7-Zip: unpacking 7z2606-extra.7z failed:`n$($r.Log)" }
}

Install-Part 'cmake' $downloads['cmake'][2] {
  param($dest)
  $s = New-Scratch 'cmake'
  Expand-Archive7 'x' (Get-Pinned 'cmake') $s
  $top = @(Get-ChildItem $s)[0].FullName
  Get-ChildItem -Force $top | Move-Item -Destination $dest
  if (-not (Test-Path (Join-Path $dest 'bin\cmake.exe'))) { throw 'cmake: bin\cmake.exe not found in the archive' }
}

Install-Part 'ninja' $downloads['ninja'][2] {
  param($dest)
  Expand-Archive7 'e' (Get-Pinned 'ninja') $dest @('ninja.exe')
}

# ---- Visual C++ 6.0 SP5 + Processor Pack, LINK with LNKCRT.dll -------------------------------------------------------
# the MSVC600 install with SP5's C1.DLL, C1XX.DLL, LIBC.LIB and the Processor Pack's C2.DLL (README.md, Toolchain)
$vc6Files = [ordered]@{  # file in the install: (where from, member, sha256)
  'VC98\Bin\C1.DLL'   = @('vs6sp5', 'vc98\bin\c1.dll', '0792033fc3d2fec262ff95478c6a9e70a06e836ed55f0a9710200fa06c204754')
  'VC98\Bin\C1XX.DLL' = @('vs6sp5', 'vc98\bin\c1xx.dll', 'f014b3bee650224adf6cb44e51f0eeac5abbf5da666fa299d5250b2f3d1937c6')
  'VC98\Lib\LIBC.LIB' = @('vs6sp5', 'vc98\lib\libc.lib', '9bfe3af117de0d676f74448666b3b906cafaba15f21dbc04b88a359426a111e0')
  'VC98\Bin\C2.DLL'   = @('vcpp5', 'c2.dll', '6c8e3988a5ccd69a9f9829b5c7512848d71c018b8d24be3928d7b00b5f79f231')
}
$vc6Checks = [ordered]@{  # the files the build runs, as installed
  'VC98\Bin\CL.EXE'     = '1bf99f206271ecdbd13da2829192ea2c02e2a44c740b8d72935d5d9cb753b156'
  'VC98\Bin\LINK.EXE'   = '4c5dc2478c91ce8e7f8fd34f38967e63a58ba459394a53e1f8ba8a80fde659f3'  # patched: LNKCRT.dll
  'VC98\Bin\LNKCRT.dll' = '9b8bd4caa73cb4a95428d8ae960d5a862463760cfbd4f123b080efd931877ddc'
}
$linkSha = '9672e578fdfaa43bdb8e9c16071682988665cb90bba2904bf02f6a5576d8ffbc'  # LINK.EXE 6.00.8447 as shipped
$linkNameOffset = 0x68cac  # the import descriptor's DLL name "MSVCRT.dll" in LINK.EXE (file offset)
$lnkcrtSrc = Join-Path $repo 'tools\toolchain\lnkcrt'
$lnkcrtKey = ((Get-ChildItem $lnkcrtSrc -File | Sort-Object Name | ForEach-Object { Get-Sha256 $_.FullName }) -join ',')

# the VS6 SP5 cab chain VS6sp51.cab .. VS6sp510.cab, unpacked once per run
$script:sp5Cabs = $null
function Get-Sp5Cabs {
  if (-not $script:sp5Cabs) {
    $s = New-Scratch 'vs6sp5'
    Expand-Archive7 'e' (Get-Pinned 'vs6sp5') $s @('VS6sp5*.cab')
    $script:sp5Cabs = $s
  }
  return $script:sp5Cabs
}

Install-Part 'msvc6' ("$($downloads['msvc600'][2]),$($downloads['vs6sp5'][2]),$($downloads['vcpp5'][2]),$lnkcrtKey") {
  param($dest)
  $s = New-Scratch 'msvc600'
  Expand-Archive7 'x' (Get-Pinned 'msvc600') $s
  $top = @(Get-ChildItem $s)[0].FullName
  Get-ChildItem -Force $top | Move-Item -Destination $dest

  $from = @{ 'vs6sp5' = (Join-Path (Get-Sp5Cabs) 'VS6sp51.cab'); 'vcpp5' = (Get-Pinned 'vcpp5') }
  $x = New-Scratch 'vc6files'
  foreach ($f in $vc6Files.Keys) {
    $src, $member, $sha = $vc6Files[$f]
    Expand-Archive7 'e' $from[$src] $x @($member)
    Copy-Checked (Join-Path $x ($member.Split('\')[-1])) (Join-Path $dest $f) $sha
  }

  # LNKCRT.dll, built with this install's own (not yet patched) cl and link (README.md, Toolchain)
  $link = Join-Path $dest 'VC98\Bin\LINK.EXE'
  Assert-Sha256 $link $linkSha
  $w = Join-Path $dest 'lnkcrt'
  New-Item -ItemType Directory -Force $w | Out-Null
  Copy-Item (Join-Path $lnkcrtSrc '*') $w
  $lib = Join-Path $dest 'VC98\Lib'
  Invoke-Vc6 $w 'CL.EXE' @('/nologo', '/c', '/O2', '/ML', '/W3', '/Folnkcrt.obj', 'lnkcrt.c') | Out-Null
  Invoke-Vc6 $w 'CL.EXE' @('/nologo', '/c', '/O2', '/ML', '/W3', '/DLNKCRT_TRACE', '/Folnkcrt-trace.obj', 'lnkcrt.c') | Out-Null
  # LINK 6 looks every forwarder's target name up in the libraries (LNK2001 for the 8 names LIBC lacks, such as
  # _initterm) but pulls nothing for it: MSVCRT.LIB after LIBC.LIB only satisfies that lookup
  $libs = @("$lib\LIBC.LIB", "$lib\kernel32.lib", "$lib\MSVCRT.LIB")
  Invoke-Vc6 $w 'LINK.EXE' (@('/nologo', '/DLL', '/NOENTRY', '/NODEFAULTLIB', '/DEF:LNKCRT.def', '/OUT:LNKCRT.dll',
    '/IMPLIB:LNKCRT.lib', '/MAP:LNKCRT.map', 'lnkcrt.obj') + $libs) | Out-Null
  Invoke-Vc6 $w 'LINK.EXE' (@('/nologo', '/DLL', '/ENTRY:lnkcrt_entry', '/NODEFAULTLIB', '/DEF:LNKCRT-trace.def',
    '/OUT:LNKCRT-trace.dll', '/IMPLIB:LNKCRT-trace.lib', '/MAP:LNKCRT-trace.map', 'lnkcrt-trace.obj') + $libs) | Out-Null
  Clear-PeTimestamps (Join-Path $w 'LNKCRT.dll')
  Clear-PeTimestamps (Join-Path $w 'LNKCRT-trace.dll')
  Assert-Sha256 (Join-Path $w 'LNKCRT-trace.dll') 'c06816ad07a81ab23a5a2057859912aab48f350e684513b7dc0bfaec89e99413'

  # LINK.EXE imports from LNKCRT.dll instead of MSVCRT.dll: 3 bytes of the import's DLL name
  $d = [System.IO.File]::ReadAllBytes($link)
  $old = [System.Text.Encoding]::ASCII.GetBytes("MSVCRT.dll`0")
  for ($i = 0; $i -lt $old.Length; $i++) { if ($d[$linkNameOffset + $i] -ne $old[$i]) { throw 'LINK.EXE: no MSVCRT.dll at the import name' } }
  $new = [System.Text.Encoding]::ASCII.GetBytes('LNKCRT.dll')
  [Array]::Copy($new, 0, $d, $linkNameOffset, $new.Length)
  [System.IO.File]::WriteAllBytes($link, $d)
  Copy-Item (Join-Path $w 'LNKCRT.dll') (Join-Path $dest 'VC98\Bin\LNKCRT.dll')
  foreach ($f in $vc6Checks.Keys) { Assert-Sha256 (Join-Path $dest $f) $vc6Checks[$f] }
}

# ---- SDK libraries ------------------------------------------------------------------------------------------------
Install-Part 'dxsdk61' $downloads['dx61'][2] {
  param($dest)
  Expand-Archive7 'x' (Get-Pinned 'dx61') $dest @('include\*', 'lib\*')
  if (-not (Test-Path (Join-Path $dest 'include\ddraw.h'))) { throw 'dxsdk61: include\ddraw.h not found in the archive' }
}

Install-Part 'dxsdk7a' $downloads['dx7a'][2] {
  param($dest)
  $x = New-Scratch 'dx7a'
  Expand-Archive7 'e' (Get-Pinned 'dx7a') $x @('DXF\lib\dinput.lib')
  Copy-Checked (Join-Path $x 'dinput.lib') (Join-Path $dest 'lib\dinput.lib') 'ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332'
}

$dx81Files = [ordered]@{  # installed: sha256 (member DXF\DXSDK\<installed>)
  'lib\ddraw.lib'          = '6e9e94271645a16f5dee111cf380eaea1dd03bafcfab676d4198cfd7900de036'
  'lib\dxguid.lib'         = '73a147b9ff6e4527e543e9a436cb244adcdae4ad89b89df51a0634f9a8c13682'
  'lib\strmiids.lib'       = '7026a267078cf2a4b98f6b0abaff33cb9a0f2a65a65f98dcbc829dcd2dc74e55'
  'lib\d3d8.lib'           = '5f410143bdc4fd43a2de62f03837aae135009952c08a1dfef19dcf2d898e75f7'
  'lib\dinput8.lib'        = '1aefd62d9df8a26aa312817bd98b2fc3340477b238c918fc9edc04f7498a5b34'
  'lib\d3dx8.lib'          = '39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28'
  # the TL's headers; ddraw.h and d3d.h stay the DirectX 6.1 SDK's for every target
  'include\d3d8.h'         = 'f7aa8a20fc0cf04e30e0faa8d2954c5a2bf9d34a1471a093e7cb36bbb0cba1df'
  'include\d3d8caps.h'     = '62ac869f16080b54185fd68b80a7d2829c49881adb6be6dc901cd99e7548fcc4'
  'include\d3d8types.h'    = '5fb192baaf08da895ec37e367d9e5e97dde5fb59ecf353d48aa93455abd968ef'
  'include\d3dx8.h'        = '67abeede962f8d5ea879d45617d17265be883abf547cb7af7ab8b679874fc8af'
  'include\d3dx8core.h'    = '31dc4b256fa533ea2dcdf2b80bf1d5a52f247ec5e2b647cec137e6ed619e9ef0'
  'include\d3dx8effect.h'  = '5c62ffbd8b584f0a281f9f9acbf9be568016146d163926d1cb8f43963e917f59'
  'include\d3dx8math.h'    = 'bfdca3f289819c319375c9052d192f1d05aed71ada6547b1b576d97b95fe91c1'
  'include\d3dx8math.inl'  = 'fc3d59fe5db1ccdbdceb3179f1d28f05a1bbd4d1b5d03a95d41a7603319f5688'
  'include\d3dx8mesh.h'    = 'f8352e32755f8245a571cb01edc5ca5c630718ff67fe632f41a36022cf254e89'
  'include\d3dx8shape.h'   = '4e6cb1a06dc360af7c50ada9d60bce21772028dea13d10f82fae4ee42ac7c2c7'
  'include\d3dx8tex.h'     = '758a424d3b22264fd9d2cb6ae9be1d2e3589ef5e95321db8f25afc6a4b3d60be'
  'include\dinput.h'       = '6e967680e4661fa9cc97f2039251870ac5f16e9b020f3bfc61d79f14a1049946'
  'include\dxfile.h'       = '058f336ccf0af82b21112086306fe8b51610eab3ad47ba586711d49a313cf045'
}
Install-Part 'dxsdk81' ("$($downloads['dx81'][2]),$($dx81Files.Count)") {
  param($dest)
  $x = New-Scratch 'dx81'
  Expand-Archive7 'x' (Get-Pinned 'dx81') $x @($dx81Files.Keys | ForEach-Object { "DXF\DXSDK\$_" })
  foreach ($f in $dx81Files.Keys) { Copy-Checked (Join-Path $x "DXF\DXSDK\$f") (Join-Path $dest $f) $dx81Files[$f] }
}

$psdkInner = @('setup\CoreSDK-common.2.0.cab', '8c679d8953ac2633e42b2a8f021709b8d02620078d0511b2437587ddd3ac0761')
$psdkLibs = [ordered]@{  # installed: (member of the inner cab, sha256)
  'Kernel32.Lib' = @('Kernel32_Lib.1D186BB7_0E01_4EF7_A17F_6F37CEEEE822', '4c6f8667c02e990c496b1054429e01f3d7d1160323ac46b7771013ceaa4cb389')
  'User32.Lib'   = @('User32_Lib.95CE7DF8_A68D_11D2_A852_00C04FC2A854', '8096fb794ee3a86d690f400d9ac7a043a3a047421e46b45bc069efc325473593')
  'Gdi32.Lib'    = @('Gdi32_Lib.EE6D822F_F27C_44A2_8A2F_707E2C2210B7', '52afc34ebfb1ee7b699cf3f36da11b963db1a754a725437c48c4c1f082b5041b')
  'AdvAPI32.Lib' = @('AdvAPI32_Lib.5671A8BE_0CD8_42AB_9777_E3AEA0E078CD', 'faf95352b1d6070d22334384f7b3be9c5499d8095e00fa9dd9c956f6e019ae6d')
  'Ole32.Lib'    = @('Ole32_Lib.E720EA89_D136_4D53_90D8_CBD30115B841', '83795e2baf174b00420286efeed81cc775f0305dabbf51f591c43ebcdd420301')
  'WinMM.Lib'    = @('WinMM_Lib.95CE7E01_A68D_11D2_A852_00C04FC2A854', 'fcee69d2bdcb20e77a88ad30fb73eeda4c08982ca8b3ba857313ec77a1000044')
  'WS2_32.Lib'   = @('WS2_32_Lib.95CE7E07_A68D_11D2_A852_00C04FC2A854', 'cc8b3c9a60650011c037a38fdafed1d42e52d87e6bf7b53e7ffb78ac6bb77650')
  # the TL's: one GUID member (Rich Utc1310_C 2179 x1, D3DX8's /DEFAULTLIB:uuid.lib)
  'Uuid.Lib'     = @('Uuid_Lib.95CE7DFA_A68D_11D2_A852_00C04FC2A854', 'ba80f212696d4cc4db453b02e64ff31c38fa8cf3b622833e7b1ee91657afa0cb')
}
Install-Part 'psdk3672' (($psdkParts -join ',') + ",$($psdkLibs.Count)") {
  param($dest)
  $first = $null
  for ($k = 1; $k -le $psdkParts.Count; $k++) {
    $p = Get-Download 'psdk3672' ($psdkUrl -f $k) 26221140 $psdkParts[$k - 1]
    if ($k -eq 1) { $first = $p }
  }
  $x = New-Scratch 'psdk3672'
  Expand-Archive7 'e' $first $x @($psdkInner[0])
  $inner = Join-Path $x ($psdkInner[0].Split('\')[-1])
  Assert-Sha256 $inner $psdkInner[1]
  $libs = Join-Path $x 'libs'
  Expand-Archive7 'e' $inner $libs @($psdkLibs.Values | ForEach-Object { $_[0] })
  foreach ($f in $psdkLibs.Keys) { Copy-Checked (Join-Path $libs $psdkLibs[$f][0]) (Join-Path $dest "Lib\$f") $psdkLibs[$f][1] }
}

Install-Part 'vc6sp5crt' $downloads['vs6sp5'][2] {
  param($dest)
  $x = New-Scratch 'vc6sp5crt'
  # vc98\lib\libcmt.lib spans volumes of the chain: 7-Zip opens it from the first
  Expand-Archive7 'e' (Join-Path (Get-Sp5Cabs) 'VS6sp51.cab') $x @('vc98\lib\libcmt.lib')
  Copy-Checked (Join-Path $x 'libcmt.lib') (Join-Path $dest 'LIBCMT.LIB') '28b9f04962378ec4668072f37d7fd2835cd6cacc17b40cf22002c57bd8e76714'
}

# ---- mss32.lib from the game's Mss32.dll -------------------------------------------------------------------------
# a stub DLL with the game DLL's export name table, LINK /DLL /IMPLIB, then LIB /CONVERT (README.md, Toolchain).
# LNKCRT_TIME stamps the members, so the libraries are reproducible.
$mssLibs = [ordered]@{
  'lib\mss32.lib'      = '3c55ba52cacba3c87e58903cb7af10e2562869e93bb840d2d3abbf66b6d9a911'  # short members
  'lib-long\mss32.lib' = 'ca9623f39ff193c9af3bd2469a969a3fca68b35bdc1c5749950fb8b2ab524e08'  # long members: the build's
}
Install-Part 'mss61c' (($mssLibs.Values -join ',') + ",$($gameFiles['Mss32.dll'])") {
  param($dest)
  $w = New-Scratch 'mss61c'
  $names = Get-ExportNames (Join-Path $GameDir 'Mss32.dll')
  if ($names.Count -ne 351) { throw "Mss32.dll: $($names.Count) export names, expected 351" }
  $stub = foreach ($n in $names) {
    if ($n -match '^([_@])(.+)@(\d+)$') {
      $k = [Math]::Floor([int]$Matches[3] / 4)
      $argList = if ($k -gt 0) { (0..($k - 1) | ForEach-Object { "int a$_" }) -join ', ' } else { 'void' }
      $cc = if ($Matches[1] -eq '_') { '__stdcall' } else { '__fastcall' }
      "__declspec(dllexport) int $cc $($Matches[2])($argList) { return 0; }"
    } else {
      "__declspec(dllexport) int __cdecl $n(void) { return 0; }"
    }
  }
  [System.IO.File]::WriteAllText((Join-Path $w 'stub.c'), (($stub -join "`n") + "`n"))
  $time = @{ LNKCRT_TIME = '0x3f7a867a' }  # the exe's link_time (CMakeLists.txt)
  Invoke-Vc6 $w 'CL.EXE' @('/nologo', '/c', '/O2', 'stub.c') | Out-Null
  Invoke-Vc6 $w 'LINK.EXE' @('/NOLOGO', '/DLL', '/NOENTRY', '/MACHINE:IX86', '/OUT:mss32.dll', '/IMPLIB:mss32.lib', 'stub.obj') $time | Out-Null
  $got = Get-ExportNames (Join-Path $w 'mss32.dll')
  if (($got -join ',') -ne ($names -join ',')) { throw 'mss32: the stub DLL does not export the same name table as Mss32.dll' }
  New-Item -ItemType Directory -Force (Join-Path $dest 'lib'), (Join-Path $dest 'lib-long') | Out-Null
  Copy-Item (Join-Path $w 'mss32.lib') (Join-Path $dest 'lib\mss32.lib')
  Invoke-Vc6 $w 'LINK.EXE' @('/LIB', '/NOLOGO', '/CONVERT', 'mss32.lib') $time | Out-Null
  Copy-Item (Join-Path $w 'mss32.lib') (Join-Path $dest 'lib-long\mss32.lib')
  foreach ($f in $mssLibs.Keys) { Assert-Sha256 (Join-Path $dest $f) $mssLibs[$f] }
}

if (Test-Path $tmpRoot) { Remove-Item -Recurse -Force $tmpRoot }

# ---- configure ----------------------------------------------------------------------------------------------------
# --fresh: a build-cmake/ configured before (another toolchain path) keeps CMAKE_AR in CMakeFiles/<version>/
Write-Host 'configure: cmake --preset vc6 --fresh'
Push-Location $repo
try {
  $r = Invoke-Native (Join-Path $tc 'cmake\bin\cmake.exe') @('--preset', 'vc6', '--fresh')
  Write-Host $r.Log
  if ($r.Code -ne 0) { throw 'configure failed' }
} finally { Pop-Location }

Write-Host ''
Write-Host 'Done. Build and compare with the originals:'
Write-Host '  .toolchain\cmake\bin\cmake --build --preset verify'
