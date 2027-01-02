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
manifest JSON. The manual source archive workflow runs qualification first.
It never publishes. The required checks are `test`, `test-windows`,
`PipeLang source policy` and `CodeQL (Actions)`.

The required source policy also checks the [agent index](agents/index.yaml).
Use schema 1, unique task names and a nonempty list of tracked Markdown files
per task. Paths start at the repository root. Keep AGENTS.md linked to the
index. Reviewers still check the meaning and completeness of each route.

## Hosted platform checks

[The platform job](../.github/workflows/ci-platform.yml) runs on GitHub-hosted
Linux and Windows x64 and ARM64, plus macOS ARM64 and, for staging and master,
macOS Intel. It verifies the pinned SDK release, platform archive and installed
manifest. For PipeLang.Storage.S3, CI checks out PipeServe at an exact commit
and stages both client libraries from Git blobs to preserve their original
bytes. The SDK verifies descriptor digests and resolves every source entry
with the manifest's SDK imports. The standalone compiler checks each distinct
closure using the SDK index and native model analysis protocol. This exercises
owned JSON codecs without loading a provider or connecting to object storage.

The macOS ARM64 caller sets `hosted-only: true` for every event in this
revision, including manual runs. The `dockpipe_m6` input remains for caller
compatibility and has no effect here. Before restoring trusted M6 routing,
pin the caller to an immutable reviewed platform workflow that includes the
publishing package filter. Keep the hosted-only override on the local workflow.

## Standalone publishing checks

[The publishing job](../.github/workflows/ci-publishing.yml) uses the same
change filter as Linux x64 and feeds the required `test` check. It covers
`Publishing.*` separately on GitHub-hosted Ubuntu 24.04 x64 because these
packages require the package client and a newer SDK. For local qualification,
follow the job's commands in a clean Linux checkout with LLVM 18, GNU binutils,
G++, jq and a fresh writable temporary directory.

1. Verify the pinned release manifest, SDK archive and installed SDK. Check
   the runtime staging helper against its recorded SHA-256 before running
   it. The helper comes from the same commit as the SDK release.
2. Compare the driver's declared graph with every publishing package.
   Pack unsigned local descriptors in an isolated directory and pin each
   descriptor digest in the compiler's source-library references.
3. Build each test entry with its package and direct dependencies. Run the
   Core and ecosystem metadata tests, including rejection cases, using
   separate temporary directories for file fixtures. The driver build
   covers Composer and SwiftPM, whose tests require external consumer runtimes
   and are skipped here.
4. Exercise the standalone Linux driver against a fresh, single-source
   fixture. Check the dry-run receipt, archive digest and extracted source
   bytes. No registry or signing key is needed.

The `publishing-driver-linux-x64` Actions artifact retains a tarball for
seven days. Extract it in a fresh directory. Run
`sha256sum --check SHA256SUMS` there to check the executable bytes. This smoke test covers
one local packaging path. It provides no evidence of registry acceptance
or execution on other operating systems.

## Reviewer libraries

The platform job checks PipeLang.Analysis using the JSON library from
each platform's pinned SDK. PipeLang.Learning has no imports and uses
the standalone model check. The two packages have no registry dependencies.
Their manifests pin the Linux x64 SDK used for production packaging.
Use the verified SDK from `sdk-dev-e2f4dab806f4719befc6824474fece38a6eab48f`
for `pipelang package pack --publisher pipelang` in a clean copy of each
package. CI checks source compatibility separately with its platform SDKs.
The 0.1.0 releases are immutable. Use a new version for changes.

For native Linux x64 consumer tests, stage each package's tests in the
source directory of an empty project. Reference the package's library.json
by digest and add its declared SDK imports. Build the entry named in the
package README and run it with no arguments. Run outside the producer
checkout with the SDK and link inputs supplied explicitly. The platform
source checks do not execute these native tests.
