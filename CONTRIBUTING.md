# Contributing to PipeLang Packages

Start with an issue describing the consumer, existing contracts, acceptance
tests and supported platforms. Check the [PipeLang PR stack](https://github.com/Dockpipe-Industries/pipelang/pulls)
before proposing a new language capability. Report security issues privately
as described in [SECURITY.md](SECURITY.md).

Branch from `dev`. Open a draft pull request back to `dev`. For dependent
changes, target the preceding branch, number each layer and state the final
landing branch. Maintainers promote through `staging` to `master`.
Keep branches current with the base and resolve review conversations before
merging. Deletion and force pushes are blocked on the three protected branches.

Use PipeLang for code and PipeView for views. Keep data and documentation in
their natural formats. Keep package changes small and document API compatibility, version impact and
any upgrade steps. Include examples and tests that run against an installed,
checksum-pinned SDK with no adjacent checkouts. Prove a cold restore, a warm
offline restore and rejection of tampered inputs for dependency changes.
Follow [AGENTS.md](AGENTS.md) for repository boundaries, readable code, typed
JSON codecs and documentation. Run [the checks](docs/validation.md) and include
commands, results and untested platforms in the pull request.

Use disposable credentials for tests. A contribution never grants registry
write access. Only maintainers authorize release and external review.
Contributions are provided under the repository's [Apache License 2.0](LICENSE).
