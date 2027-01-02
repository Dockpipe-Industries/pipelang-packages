# Publishing.Driver

Build with the [standalone CI recipe](../../.github/workflows/ci-publishing.yml)
on Linux x64. Run with a trusted absolute executable path and a fresh output
directory for each call.

```sh
driver=/opt/reviewed/publishing-driver
out=$(mktemp -d)
"$driver" create nuget "$PWD" nuget.json "$out" "$PATH" "" "" "$driver"
out=$(mktemp -d)
"$driver" dry-run sdk "$PWD" sdk-release.json "$out" "$PATH" "$SDK_NATIVE_PREFIX" "$PIPELANG_BIN" "$driver"
out=$(mktemp -d)
"$driver" registry-check sdk "$PWD" registries.json "$out" "$PATH" "" "" "$driver"
```

The manifest and source paths are relative to the project root. Use update
with a matching request to prepare a new version. See ReleaseManifest,
PublisherInventory and Publishing.Core.ReleaseRequest for the input shapes.
The final argument is the same trusted binary for bounded child workers.
On success inspect release/plan.json and review.json, report.json with linked
readiness files, or registry-review.json respectively. Report checks reflect
supplied policy snapshots, never a live account query.

Each SDK target has its own directory, numbered from zero in manifest order.
Resolve both `filename` and `readiness` relative to the directory containing
`report.json`. Two targets can produce the same basename. For example, the
first archive can be `target0/demo-bash-0.1.0.tar.gz` while a different target
writes `target1/demo-bash-0.1.0.tar.gz`. Verify each archive against its own
digest. npm readiness uses the staged package metadata from the verified build.
