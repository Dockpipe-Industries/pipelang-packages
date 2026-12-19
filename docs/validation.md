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
Use the same commands from [the platform job](../.github/workflows/ci-platform.yml)
for local qualification. Add installed consumer tests with the first package.
The manual source archive workflow runs qualification first. It never publishes.

Linux and Windows run on x64 and ARM64. macOS runs on ARM64 with Intel on
staging and master. The M6 group accepts a pinned workflow revision for
trusted events. Forks and dev pushes use hosted runners. Required checks are
`test`, `test-windows`, `PipeLang source policy` and `CodeQL (Actions)`.

The required source policy also checks the [agent index](agents/index.yaml).
Use schema 1, unique task names and a nonempty list of tracked Markdown files
per task. Paths start at the repository root. Keep AGENTS.md linked to the
index. Reviewers still check the meaning and completeness of each route.
