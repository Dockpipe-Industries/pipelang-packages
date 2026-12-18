# Package layout

Create one directory per published package, named for the public import.
Include `pipelang.json`, `README.md`, `src/` and `tests/`. Generate
`pipelang.lock.json` for dependencies using the pinned SDK. Keep generated
caches, private registry state and signing material outside the source tree.
Package releases are immutable and versioned independently of the compiler.
