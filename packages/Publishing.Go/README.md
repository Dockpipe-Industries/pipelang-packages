# Publishing.Go

Call `GoPublisher.Prepare(request, token)` with the verified
`Publishing.Core` dependency and the SDK imports in the manifest.
The plan returns `go-release.json`. It never changes a repository, creates a
tag, contacts a proxy or runs the Go toolchain.

For TestPipe select `go`, the absolute `sdk/go` directory, repository
`https://github.com/Dockpipe-Industries/testpipe` and module name
`github.com/Dockpipe-Industries/testpipe/sdk/go`. Leave scope, archive fields
and files empty. The restricted reader expects a canonical first-line module
declaration and no development replacements. Review the complete graph with
Go before release.

For `create` with `1.0.0`, the proposed tag is `sdk/go/v1.0.0`. Run
`go mod tidy` in a trusted copy and inspect changes. Run `go test ./...`.
For TestPipe's optional native API, use the matching installed TestPipe SDK
and run `go test -tags testpipe_sdk ./native/...` with cgo enabled.
For `update`, pass the exact prior version, compare exported APIs and keep
the prior tag immutable. Prepare a new v2+ module separately with the matching
major suffix. The tag prefix excludes that suffix. After owner approval and
tag availability, check the exact module version in a clean consumer.

See [publishing a Go module](https://go.dev/doc/modules/publishing) and the
[module tag rules](https://go.dev/ref/mod#vcs-version). The test entry takes
an empty writable fixture directory as its first argument.
