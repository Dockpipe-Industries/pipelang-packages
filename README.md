# PipeLang Packages

Independently versioned official libraries for [PipeLang](https://github.com/Dockpipe-Industries/pipelang).
Each package under [packages](packages/) owns its API, dependencies and tests.
The registry is read-only for consumers. Downloading a package requires no
DockPipe installation, publishing credential or cloud account.

The reviewer consumes two source packages at a pinned revision.
[PipeLang.Analysis](packages/PipeLang.Analysis/) selects semantic evidence.
[PipeLang.Learning](packages/PipeLang.Learning/) combines observations and
estimates rates. Each includes a package manager descriptor and standalone
consumer tests. See [storage](docs/features/storage.md) for object storage.

- [Contributing](CONTRIBUTING.md)
- [Validation](docs/validation.md)
- [Security reporting](SECURITY.md)
- [Apache License 2.0](LICENSE)

## Offline SDK distribution

[Publishing libraries](docs/features/publishing.md) prepare first releases and
updates from standalone PipeLang programs. Publishing.Driver exposes the same
typed operations to workflow hosts.
