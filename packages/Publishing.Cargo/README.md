# Publishing.Cargo

Call `CargoPublisher.Prepare(request, token)` with the verified
`Publishing.Core` dependency and the SDK imports in the manifest.
Select `cargo`, an absolute crate root and a simple crate name. Leave the
archive fields and files empty. The result contains a proposed Cargo.toml
and a typed crate-review.json receipt recording source, proposed package and
library names. Preparation never runs a build script or contacts crates.io.

## Package and library names

Leave `scope` empty to keep the package name. For an intentional rename
only, set `scope` to the original package name and `name` to the proposed
one. This requires an exact source name match and `publish = false`.
The candidate adds a `[lib]` table with the original Rust library name,
converting hyphens to underscores. It preserves the publication block.

TestPipe uses `sdk/rust`, `scope` of `testpipe`, `name` of `testpipe-sdk`,
license `Apache-2.0`, version `1.0.0` and repository
`https://github.com/Dockpipe-Industries/testpipe`. A consumer can depend
on `testpipe-sdk` and still write `use testpipe::Report;`.
**Publication is blocked** until the owner separately reviews the crate
policy. For `create`, check name availability and account ownership. For
`update`, supply the previous released version and compare the public API.
Always start from the standalone source manifest.

## Local checks

This adapter accepts a single LF-delimited `[package]` table with simple
double-quoted values in `key = value` form and boolean publish policy.
Workspaces, comments, existing library targets, complex TOML and dependency
tables require separate review. The test entry takes an empty writable
fixture directory and optionally a second path to TestPipe's Rust source.
With both arguments it writes `candidate.toml` in the fixture directory.

Apply the proposal as Cargo.toml in a trusted disposable copy. For TestPipe,
set `TESTPIPE_LIB_DIR` and the platform loader path to the installed SDK
library directory. Regenerate the lockfile for the renamed, dependency-free
crate, inspect the change and run the local checks.

```sh
cargo generate-lockfile --offline
cargo test --locked --offline
cargo package --list --offline --allow-dirty
cargo package --locked --offline --allow-dirty
```

Verify a separate consumer with a path dependency on the extracted crate
under `target/package/testpipe-sdk-1.0.0` and the original import. Review
the crate's repository metadata before any submission.

See [Cargo packaging](https://doc.rust-lang.org/cargo/commands/cargo-package.html)
and [crates.io publishing](https://doc.rust-lang.org/cargo/reference/publishing.html).
