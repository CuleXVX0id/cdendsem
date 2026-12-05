# Generate 1 MiB using the .NET cryptographic random-number API.
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$BaseDir = Split-Path -Parent $ScriptDir
$OutDir = Join-Path $BaseDir "outputs"
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

$Bytes = New-Object byte[] 1048576
$Rng = [System.Security.Cryptography.RandomNumberGenerator]::Create()
try {
    $Rng.GetBytes($Bytes)
    [System.IO.File]::WriteAllBytes((Join-Path $OutDir "windows_cng.bin"), $Bytes)
}
finally {
    $Rng.Dispose()
}

Write-Host "Generated 1 MiB using .NET RandomNumberGenerator."
Get-Item (Join-Path $OutDir "windows_cng.bin") | Select-Object Name, Length
