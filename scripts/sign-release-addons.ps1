param(
    [Parameter(Mandatory)]
    [string]$ReleaseDirectory
)

$ErrorActionPreference = 'Stop'

if (-not $env:DISPLAY_COMMANDER_SIGNING_PFX_BASE64 -or -not $env:DISPLAY_COMMANDER_SIGNING_PFX_PASSWORD) {
    throw 'Set both DISPLAY_COMMANDER_SIGNING_PFX_BASE64 and DISPLAY_COMMANDER_SIGNING_PFX_PASSWORD in the display-commander-signing environment.'
}
if (-not $env:DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX) {
    throw 'Set the repository variable DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX to the public signing certificate.'
}

$addons = foreach ($name in 'zzz_display_commander.addon32', 'zzz_display_commander.addon64') {
    Get-Item -LiteralPath (Join-Path $ReleaseDirectory $name)
}

$sdkBin = Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10\bin'
$signTool = Get-ChildItem -LiteralPath $sdkBin -Directory |
    Where-Object { $_.Name -as [version] } |
    Sort-Object { [version]$_.Name } -Descending |
    ForEach-Object { Join-Path $_.FullName 'x64\signtool.exe' } |
    Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } |
    Select-Object -First 1
if (-not $signTool) {
    throw 'Windows SDK SignTool was not found.'
}

$pfxPath = Join-Path $env:RUNNER_TEMP "$([guid]::NewGuid()).pfx"
$importedCertificates = @()
$rootStore = $null
$trustedCertificate = $null
try {
    $password = ConvertTo-SecureString $env:DISPLAY_COMMANDER_SIGNING_PFX_PASSWORD -AsPlainText -Force
    [IO.File]::WriteAllBytes($pfxPath, [Convert]::FromBase64String($env:DISPLAY_COMMANDER_SIGNING_PFX_BASE64))
    $importedCertificates = @(Import-PfxCertificate -FilePath $pfxPath -Password $password -CertStoreLocation Cert:\CurrentUser\My)
    Remove-Item -LiteralPath $pfxPath

    $signers = @($importedCertificates | Where-Object { $_.HasPrivateKey })
    if ($signers.Count -ne 1 -or $signers[0].Subject -ne $signers[0].Issuer) {
        throw 'The signing PFX must contain one self-signed code-signing certificate with its private key.'
    }
    $signer = $signers[0]
    if ([Convert]::ToHexString($signer.RawData) -ne $env:DISPLAY_COMMANDER_SIGNING_CERT_DER_HEX) {
        throw 'The signing PFX certificate differs from the certificate pinned in the release build.'
    }

    # Trust only the public certificate on this runner so SignTool can verify the embedded signatures.
    $rootStore = [Security.Cryptography.X509Certificates.X509Store]::new('Root', 'LocalMachine')
    $rootStore.Open('ReadWrite')
    $publicCertificate = [Security.Cryptography.X509Certificates.X509Certificate2]::new($signer.RawData)
    if (-not $rootStore.Certificates.Contains($publicCertificate)) {
        $rootStore.Add($publicCertificate)
        $trustedCertificate = $publicCertificate
    }

    foreach ($addon in $addons) {
        & $signTool sign /fd SHA256 /sha1 $signer.Thumbprint $addon.FullName
        if ($LASTEXITCODE -ne 0) {
            throw "SignTool could not sign $($addon.Name) (exit $LASTEXITCODE)."
        }
        & $signTool verify /pa $addon.FullName
        if ($LASTEXITCODE -ne 0) {
            throw "SignTool could not verify $($addon.Name) (exit $LASTEXITCODE)."
        }
    }
}
finally {
    Remove-Item -LiteralPath $pfxPath -ErrorAction SilentlyContinue
    if ($rootStore) {
        try {
            if ($trustedCertificate) {
                $rootStore.Remove($trustedCertificate)
            }
        }
        finally {
            $rootStore.Dispose()
        }
    }
    foreach ($certificate in $importedCertificates) {
        Remove-Item -LiteralPath "Cert:\CurrentUser\My\$($certificate.Thumbprint)" -DeleteKey
    }
}
