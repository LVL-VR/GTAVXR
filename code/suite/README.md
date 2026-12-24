# GTAVXR Suite development sources

This public 1.1.0 build exercises the interface and synthetic installer fixtures.
For the playable version, download [GTAVXR.exe](https://github.com/LVL-VR/GTAVXR/releases/latest).

Use Windows x64, PowerShell 7, .NET Framework 4.x with WPF, Python 3.14 and a compatible
x64 Zstandard DLL. The loader verifies the DLL's SHA-256 against the value in `src/Engine/EmbeddedRelease.cs` (8F07E1112ED283E5CD2798833E9A3C32D8961381BC36DA04AF57A1B0CA9BD40B). Run these commands from this directory with fresh output paths.
Replace the DLL path with the one on your system.

```powershell
pwsh -NoProfile -File tools/build.ps1 -Output out
python tools/bundle_fixtures.py out/fixtures "C:/path/to/libzstd.dll"
$out = (Resolve-Path ./out).Path
$arguments = '--bundle-fixtures "{0}\fixtures" "{0}\test" "{0}\result.json"' -f $out
$check = Start-Process ./out/GTAVXR.exe -ArgumentList $arguments -Wait -PassThru
if ($check.ExitCode -ne 0) { throw "Fixture check failed" }
Get-Content out/result.json
```

The result should report `PASS_SYNTHETIC_BUNDLE_FIXTURES` for ten cases.
The test build accepts `--version`, `--bundle-fixtures`, `--render-all` and
`--runtime-report`. It rejects normal play, real game archives and release
bundles. Tests that need the private content provider, including map archive
parsing, are outside this build. See [the Zstandard license](LICENSES/Zstandard.txt).
