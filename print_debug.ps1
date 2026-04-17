#!/usr/bin/env pwsh

$examples = @(
    "examples/while.unn",
    "examples/forloop.unn",
    "examples/ifstatements.unn",
    "examples/fizzbuzz.unn",
    "examples/functions.unn"
)

foreach ($example in $examples) {
    $outputname = [System.IO.Path]::GetFileNameWithoutExtension($example)
    $debugfile = "$outputname`_debug.txt"
    
    Write-Host "Processing: $example"
    Write-Host "Output file: $debugfile`n"
    
    ./unn.exe "$example" "$outputname`_out" 2>&1 | Out-File -FilePath $debugfile
    
    Write-Host "Saved to: $debugfile`n"
    Write-Host "-------------------------------------------`n"
}
