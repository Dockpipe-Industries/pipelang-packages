# PipeLang Packages

Independently versioned official libraries for [PipeLang](https://github.com/Dockpipe-Industries/pipelang).
Each package under [packages](packages/) owns its API, dependencies and tests.
The registry is read-only for consumers. Downloading a package requires no
DockPipe installation, publishing credential or cloud account.

This repository is being initialized. There are no published packages from
this checkout yet. See the [storage feature](docs/features/storage.md) for the
first planned libraries and their dependency boundaries.

- [Contributing](CONTRIBUTING.md)
- [Validation](docs/validation.md)
- [Security reporting](SECURITY.md)
- [Apache License 2.0](LICENSE)

## Offline SDK distribution

[Publishing libraries](docs/features/publishing.md) prepare first releases and
updates from standalone PipeLang programs. Publishing.Driver exposes the same
typed operations to workflow hosts.
