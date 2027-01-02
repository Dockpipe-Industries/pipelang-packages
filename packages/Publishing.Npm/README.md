# Publishing.Npm

Install the SDK pinned in [pipelang.json](pipelang.json) and restore
`Publishing.Core@0.1.0` from a trusted registry. Import `Publishing.Core`
and this package. The [test application](tests/Entry.pipe) demonstrates a
complete schema 1 request. Use a stable three-part version and an absolute
source directory. A cancelled token propagates as cancellation. Preparation
returns metadata in memory and requires no DockPipe installation or credentials.

```pipelang
var plan = try NpmPublisher.Prepare(request, token);
bool privatePackage = try NpmPublisher.IsPrivate(request, token);
bool repositoryMatches = try NpmPublisher.RepositoryMatches(request, token);
string filename = try NpmPublisher.Build(request, directory, searchPath, token);
```

## Prepare and verify

Set `ecosystem` to `npm`, include any organization in the name and leave
`scope` empty. Select 1–128 explicit `dist/` JavaScript and declaration files.
The schema 1 `sdk-release.json` uses the source directory's last component.
Place the manifest alongside the directory for the optional SDK dry run.

For TestPipe, use `sdk/typescript`, `@dockpipe/testpipe`, `dist/index.js`
and `dist/index.d.ts`. Prepare the trusted distribution and dependencies
before building. TestPipe's private flag must remain set. The candidate
omits package scripts and preserves package visibility, engines, exports
and direct dependencies. The actual Koffi binding needs the matching
platform binary and native TestPipe library for a separate runtime test.

Check `RepositoryMatches` alongside `IsPrivate` for release readiness.
The repository must match the requested HTTPS URL exactly, allowing a
`git+` prefix and a `.git` suffix. Use a URL string or an object with
`url` and an optional `type` of `git`. A matching URL is packaged in
canonical Git form. Missing, unsupported or mismatched metadata returns
false and the local dry run omits the repository from its candidate.
This check neither changes visibility nor verifies registry access.
Keep TestPipe private while it lacks an authorized publisher.

Use Linux, GNU coreutils, findutils, tar, gzip, cmp, Node.js, npm and
standalone copies of Yarn Classic and pnpm. Set `directory` to a private,
empty absolute scratch directory. Supply trusted absolute executable
directories in `searchPath`, separated by colons. `Build` checks all three
clients. `BuildFor(request, directory, searchPath, consumers, token)`
accepts a unique list containing `npm` with optional `yarn` and `pnpm`.

The builder verifies regular selected inputs of 1–16,777,216 bytes, checks
the exact tarball inventory and compares installed bytes. The project must
use ESM with an import export and optional types. Preinstall at most 32
direct dependencies at exact stable versions. They cannot require nested
or peer dependencies. Optional binaries are omitted during local installs.
Yarn Classic uses a disposable dependency copy with optional edges removed.
Only the verified candidate basename is returned. Discard scratch state on
failure or cancellation.

Run `NpmTests.Entry.Main` with no arguments for planning checks or with
one private scratch parent for parser and visibility checks. Run again
with the same parent followed by `repository` to test metadata alignment.
Supply the request JSON path, empty workspace and tool search path for a real build.
Append `npm` for the single-client variant.

## Maintainer review

For `create`, leave `previous` empty and confirm namespace ownership and
visibility using the [scoped package guide](https://docs.npmjs.com/creating-and-publishing-scoped-public-packages/).
For `update`, supply the old version, verify maintainer access and review
[versioning](https://docs.npmjs.com/updating-your-published-package-version-number/).
Check exports and dependency changes for downstream users. Registry delivery
requires a separate decision. Never submit a private candidate.
