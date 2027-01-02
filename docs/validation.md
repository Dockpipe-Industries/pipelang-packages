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
staging and master. The ARM64 job uses hosted macOS until the updated
SDK import check is approved for the M6 runner group. Required checks are
`test`, `test-windows`, `PipeLang source policy` and `CodeQL (Actions)`.

The required source policy also checks the [agent index](agents/index.yaml).
Use schema 1, unique task names and a nonempty list of tracked Markdown files
per task. Paths start at the repository root. Keep AGENTS.md linked to the
index. Reviewers still check the meaning and completeness of each route.

## Reviewer libraries

The platform job checks PipeLang.Analysis using the JSON library from
each platform's pinned SDK. PipeLang.Learning has no imports and uses
the standalone model check. The two packages have no registry dependencies.
Their manifests pin the Linux x64 SDK used for production packaging.
Use the verified SDK from `sdk-dev-897107e70cc989539db9467b59b09bbaae5a8f0b`
for `pipelang package pack --publisher pipelang` in a clean copy of each
package. CI checks source compatibility separately with its platform SDKs.
The 0.1.0 releases are immutable. Use a new version for changes.

For native Linux x64 consumer tests, stage each package's tests in the
source directory of an empty project. Reference the package's library.json
by digest and add its declared SDK imports. Build the entry named in the
package README and run it with no arguments. Run outside the producer
checkout with the SDK and link inputs supplied explicitly. The platform
source checks do not execute these native tests.
