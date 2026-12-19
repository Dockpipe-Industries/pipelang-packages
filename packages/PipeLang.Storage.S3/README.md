# PipeLang.Storage.S3

This package provides signed, path-style object storage through
`PipeServe.Client` and its native streaming implementation. It runs independently
of DockPipe. It does not implement registry policy or own a publisher key.

## Standalone build

Use the SDK matching the package manifest. The SDK distribution includes
`PipeLang.Packages`. Its installer does not fetch this package to bootstrap itself.
Use a trusted registry with signed releases of both PipeServe libraries and this
package. Bind the expected publisher for all three names in the consuming
project. Select the SDK imports listed in [pipelang.json](pipelang.json).
Generate the lock with `pipelang package update`, then run `pipelang package install`.
Check `pipelang package install --offline` against the same cache.

Build with the selected SDK prefix, manifest and independently trusted SHA-256,
plus the matching `transfer-native.json` and its trusted SHA-256 using the
compiler's native dependency options. The SDK OpenSSL handoff produces that
descriptor. Do not add the provider to the registry bootstrap. Linux static applications resolve IPv4 through the host's
`/usr/bin/getent` under SDK process supervision. macOS and Windows use
the OS resolver directly. Supply a lowercase HTTPS DNS name with an
optional decimal port from 1 through 65535. The port stays in the signed Host
header. TLS authenticates the DNS name without the port.

The platform archive supplies `resolve_ipv4`, `wait_milliseconds`,
`current_executable`, `system_root`, `temporary_directory` and
`release_directory`. Stage the matching archive and descriptor together.
Each child uses its wave's private directory for nested temporary files.
Windows children receive the OS-reported SystemRoot for Winsock. Workers
receive the profile path and open it locally. They inherit no user environment.

## Transfer lifecycle

Supply a private profile to `S3Connection.Open`. The JSON fields are `endpoint`,
`bucket`, `region`, `authority_file`, `access_key` and `secret_key`. Use an absolute
PEM trust bundle path. Supply the expected origin and bucket independently.
Keep the profile outside artifact, state and source directories.

Use a dedicated `TransferLedger` per plan identity and destination. Open it before
transfer and close it on every outcome. Pass the current receipts to
`BulkUpload.Run`. A new generation requires full SHA-256 readback before its
receipt is durable. A trusted receipt still requires a matching HEAD. An
immutable conflict stops publication. Completion markers wait for payloads.
Interrupted multipart writes attempt abort. Rerun the same plan to reconcile
completed objects.

For concurrent transfers use `ParallelUpload.Run` with the selected profile,
destination, budget and session. The host executable must dispatch the
worker entry before handling its normal arguments.

```pipelang
if (args.Count == 3 && args.At(0) == "s3-worker")
    return TransferWorker.Run(args.At(1), args.At(2), token);
```

The coordinator starts bounded waves of the current executable through
PipeLang.Processes. Object workers and multipart workers share the configured
request ceiling through the product of their limits. Each child receives a
profile path and object mapping. Keep the profile private. Only the parent
updates durable receipts. It rechecks the payloads before admitting markers.
A failed part prevents completion and triggers abort. Replayable requests
retry selected transient HTTP responses up to three total attempts. Multipart
initiation and completion are never replayed automatically.

`RequirePartETag` opts into a provider with the traditional single-part or
multipart MD5 ETag convention. It requires SHA-256 metadata and the expected
ETag for objects without external evidence. Keep the default full-readback
policy for stores with opaque ETags. The platform provider must export
`checksum_md5_begin` for compatibility mode.

## Tests

`StorageTests.Entry.Run` exercises request signing, dry runs, object ordering
and rejection cases. `StorageTests.Probe.Run` is an isolated TLS fixture for
an 8 MiB part followed by a three-byte tail, a full GET and a second HEAD.
Use only its synthetic credentials and loopback peer. No release or registry
credentials belong in these tests.
