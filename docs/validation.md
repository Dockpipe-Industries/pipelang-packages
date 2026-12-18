# Validation

Use CMake 3.21.1 or newer and a native C++20 compiler. On a clean checkout,
install the checksum-locked DockPipe CLI into a fresh directory outside the
working tree. Set `DOCKPIPE_BIN` to its absolute executable path.

```sh
cmake -DOUTPUT_DIRECTORY="$RUNNER_TEMP/dockpipe" -P tooling/bootstrap-dockpipe.cmake
export DOCKPIPE_BIN="$RUNNER_TEMP/dockpipe/dockpipe"
"$DOCKPIPE_BIN" --workflow-file workflows/build/config.yml
"$DOCKPIPE_BIN" --workflow-file workflows/check/config.yml
"$DOCKPIPE_BIN" --workflow-file workflows/test/config.yml
"$DOCKPIPE_BIN" --workflow-file workflows/release/config.yml
```

For local use set `RUNNER_TEMP` to a disposable directory first. On Windows use
the locked `dockpipe.exe`. The native checker rejects linked entries, case
collisions, embedded dependencies, caches and incomplete package layouts.
It does not implement the language's manifest or signature verifier. Add
installed SDK consumer tests with the first package. The source archive under
`bin/` is for inspection only. No registry writes occur.

The CI matrix covers Linux x64 and ARM64, Windows x64 and ARM64 and macOS ARM64.
Intel macOS runs for staging and master. M6 is restricted to the approved
workflow revision and trusted events. Forks and dev push builds use hosted
runners. The protected checks are `test`, `test-windows`, `CodeQL (C/C++)`
and `CodeQL (Actions)`.
