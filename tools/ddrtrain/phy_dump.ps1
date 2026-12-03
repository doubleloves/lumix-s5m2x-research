# phy_dump.ps1 -- one-click read-only DDR PHY register dump over service mode.
#
# Usage:
#   .\phy_dump.ps1 -DryRun              # print the plan (no device needed)
#   .\phy_dump.ps1 -Stage probe         # 16 halfword reads, sanity check
#   .\phy_dump.ps1                      # timing block, 142 reads (~30-60 s)
#   .\phy_dump.ps1 -Stage extra         # +485*2 reads
#   .\phy_dump.ps1 -All                 # everything, 5724 reads
param(
    [string]$Stage = "timing",
    [switch]$All,
    [switch]$DryRun,
    [int]$Limit = 0,
    [string]$Method = "half"
)
$ErrorActionPreference = "Stop"
$py = ".venv\Scripts\python.exe"
$tool = "tools/ddrtrain\phy_dump.py"
if (-not (Test-Path $py)) { throw "python not found: $py" }
$args2 = @($tool, "--stage", $(if ($All) { "all" } else { $Stage }), "--method", $Method)
if ($DryRun) { $args2 += "--dry-run" }
if ($Limit -gt 0) { $args2 += @("--limit", "$Limit") }
& $py @args2
exit $LASTEXITCODE
