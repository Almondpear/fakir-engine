param(
    [Parameter(ValueFromRemainingArguments=$true)]
    [string[]]$ExcludePatterns = @()
)
$lastSeen = $false

while ($true) {
    Clear-Host
    Write-Host "SSID lll+ Authentifizierung (aktualisiert: $(Get-Date -Format HH:mm:ss))"
    Write-Host "--------------------------------------------------------------"

        Write-Host "Ausgeschlossen: $($ExcludePatterns -join ', ')" -ForegroundColor DarkGray
        Write-Host ""
    

    $nets = netsh wlan show networks
    $ssid = ""
    $ocamSeen = $false

    foreach ($line in $nets) {

        # SSID extrahieren
        if ($line -match "^SSID\s+\d+\s+:\s+(.*)$") {
            $ssid = $Matches[1]
            continue
        }

        # Authentifizierung extrahieren
        if ($line -match "Authentifizierung\s+:\s+(.*)$") {
            $auth = $Matches[1]

            # Exclude-Filter
            $excluded = $false
            foreach ($pattern in $ExcludePatterns) {
                if ($pattern -and $ssid -like "*$pattern*") {
                    $excluded = $true
                    break
                }
            }

            if ($excluded) {
                continue
            }

            # OCAM hervorheben + Beep
            if ($ssid -match "OCAM") {
                $ocamSeen = $true
                Write-Host "$ssid  |  $auth" -ForegroundColor Green

                if (-not $lastSeen) {
                    [console]::beep(1000, 300)
                    [console]::beep(1500, 300)
                    $lastSeen = $true
                }
            }
            else {
                Write-Host "$ssid  |  $auth"
            }
        }
    }

    if (-not $ocamSeen) {
        $lastSeen = $false
    }

    Start-Sleep -Milliseconds 500
}
