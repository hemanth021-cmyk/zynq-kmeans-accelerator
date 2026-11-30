param(
    [string]$CsvPath = "data\CC GENERAL.csv",
    [string]$CentroidPath = "python\cc_centroids.npy",
    [string]$OutputDirectory = "baremetal\sdcard"
)

$ErrorActionPreference = "Stop"
$invariant = [Globalization.CultureInfo]::InvariantCulture
$features = @("BALANCE", "PURCHASES", "CREDIT_LIMIT")
$rows = Import-Csv $CsvPath
$columns = @{}

foreach ($feature in $features) {
    $values = @($rows | ForEach-Object {
        $text = $_.$feature
        if (-not [string]::IsNullOrWhiteSpace($text)) {
            [double]::Parse($text, $invariant)
        }
    } | Sort-Object)
    if ($values.Count -eq 0) { throw "No values found for $feature" }
    $middle = [int]($values.Count / 2)
    if (($values.Count % 2) -eq 0) {
        $median = ($values[$middle - 1] + $values[$middle]) / 2.0
    } else {
        $median = $values[$middle]
    }
    $columns[$feature] = [pscustomobject]@{
        Values = $values
        Median = $median
        Min = [double]$values[0]
        Max = [double]$values[$values.Count - 1]
    }
}

New-Item -ItemType Directory -Force $OutputDirectory | Out-Null
$pointsPath = Join-Path $OutputDirectory "points.bin"
$centroidsPath = Join-Path $OutputDirectory "cent.bin"

$pointStream = [IO.File]::Open($pointsPath, [IO.FileMode]::Create)
$pointWriter = [IO.BinaryWriter]::new($pointStream)
$pointWriter.Write([uint32]$rows.Count)
foreach ($row in $rows) {
    foreach ($feature in $features) {
        $text = $row.$feature
        $value = if ([string]::IsNullOrWhiteSpace($text)) { $columns[$feature].Median } else { [double]::Parse($text, $invariant) }
        $scaled = (($value - $columns[$feature].Min) / ($columns[$feature].Max - $columns[$feature].Min)) * 255.0
        $scaled = [math]::Max(0.0, [math]::Min(255.0, $scaled))
        $pointWriter.Write([byte][math]::Floor($scaled))
    }
}
$pointWriter.Dispose()
$pointStream.Dispose()

$npy = [IO.File]::ReadAllBytes($CentroidPath)
$headerLength = [BitConverter]::ToUInt16($npy, 8)
$dataOffset = 10 + $headerLength
if ($npy.Length -lt ($dataOffset + 12)) { throw "Centroid NPY file does not contain 4x3 uint8 values" }

$centroidStream = [IO.File]::Open($centroidsPath, [IO.FileMode]::Create)
$centroidWriter = [IO.BinaryWriter]::new($centroidStream)
$centroidWriter.Write([byte]16)
for ($cluster = 0; $cluster -lt 16; $cluster++) {
    $sourceCluster = [math]::Min($cluster, 3)
    for ($channel = 0; $channel -lt 3; $channel++) {
        $centroidWriter.Write($npy[$dataOffset + ($sourceCluster * 3) + $channel])
    }
}
$centroidWriter.Dispose()
$centroidStream.Dispose()

Write-Output "Created $pointsPath ($((Get-Item $pointsPath).Length) bytes)"
Write-Output "Created $centroidsPath ($((Get-Item $centroidsPath).Length) bytes)"
