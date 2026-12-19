# Validation

CI calls the organization’s [source language policy](https://github.com/Dockpipe-Industries/.github/pull/28)
with `PipeLang, PipeView`. It checks tracked filenames, including build files.
Data, documentation and unknown extensions pass. The check cannot identify
disguised source. Keep workflow steps limited to setup and validation.

The shared file check rejects compiled binaries, vendored dependency
directories, archives (including ZIP containers) and Git blobs larger than
10 MiB. It inspects names and file headers without extracting archives.
Keep dependencies in manifests and lockfiles. The limit applies to the
tracked pointer for Git LFS files.

Check each package against [the layout](../packages/README.md). CI checks
for links, embedded dependencies, case collisions, missing files and invalid
manifest JSON. It verifies the pinned SDK release, platform archive and
installed manifest before checking entries under each package's `src/`.
For PipeLang.Storage.S3, CI checks out PipeServe at an exact commit and
stages both client libraries from Git blobs to preserve their original bytes.
The SDK verifies the descriptor digests and resolves every entry with the
manifest's SDK imports. The standalone compiler checks each distinct closure
using the SDK index and the native model analysis protocol. This exercises
owned JSON codecs without loading a provider or connecting to object storage.
Use the same commands from [the platform job](../.github/workflows/ci-platform.yml)
for local qualification. Add installed consumer tests with the first package.
The manual source archive workflow runs qualification first. It never publishes.

Linux and Windows run on x64 and ARM64. macOS runs on ARM64 with Intel on
staging and master. ARM64 uses hosted runners until the S3-aware workflow has a reviewed
revision on the M6 allowlist. Keep the M6 restriction in place. Required checks are
`test`, `test-windows`, `PipeLang source policy` and `CodeQL (Actions)`.
