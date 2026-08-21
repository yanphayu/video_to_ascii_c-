param(
    [Parameter(Position = 0)]
    [string]$filename
)

$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path

if ($filename) {
    $files = Get-ChildItem $filename
} else {
    $files = Get-ChildItem *.cpp
}

foreach ($f in $files) {
    $Exe = [System.IO.Path]::GetFileNameWithoutExtension($f.Name) + ".exe"
    & C:\msys64\ucrt64\bin\g++.exe $f.Name -o $Exe -IC:/msys64/ucrt64/include/opencv5 -LC:/msys64/ucrt64/lib -lopencv_core -lopencv_imgproc -lopencv_imgcodecs -lopencv_highgui -lopencv_videoio -lwinmm -lwinmm
    if ($?) {
        & ".\$Exe"
    }
}
