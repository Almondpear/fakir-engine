$root = "."

$dirs = @(
    "$root/include/fakir/mandelflight",
    "$root/src/fakir/mandelflight"
)

$files = @(
    # Header
    "$root/include/fakir/mandelflight/flight_engine.hpp",
    "$root/include/fakir/mandelflight/flight_level.hpp",
    "$root/include/fakir/mandelflight/flight_state.hpp",
    "$root/include/fakir/mandelflight/flight_camera.hpp",

    # Source
    "$root/src/fakir/mandelflight/flight_engine.cpp",
    "$root/src/fakir/mandelflight/flight_level.cpp",
    "$root/src/fakir/mandelflight/flight_state.cpp",
    "$root/src/fakir/mandelflight/flight_camera.cpp"
)

foreach ($d in $dirs) {
    New-Item -ItemType Directory -Force -Path $d | Out-Null
}

foreach ($f in $files) {
    New-Item -ItemType File -Force -Path $f | Out-Null
}

Write-Host "mandelflight Modulstruktur erfolgreich erstellt."
