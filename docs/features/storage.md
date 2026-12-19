# Standalone storage and publishing

## Feature

A PipeLang developer can transfer and verify immutable objects without
installing DockPipe. A DockPipe workflow can call the same library with a
scoped service identity. The package manager can restore public packages
over HTTPS without installing the S3 provider or contacting a private API.

## Dependency order

1. Qualify the outbound [PipeServe client](https://github.com/Dockpipe-Industries/pipeserve/issues/17)
   and its [independent distribution](https://github.com/Dockpipe-Industries/pipeserve/issues/34).
   The installed SDK must bootstrap offline without fetching its own transport.
2. Define a provider-independent storage API and test it with a local provider.
   Confirm bounded streaming, cancellation, durable progress and clean retry.
3. Implement S3-compatible storage through the client. Preserve request budgets,
   multipart integrity, conflicting-object rejection, conditional writes,
   trusted receipts and current remote verification. Test interrupted uploads,
   changed metadata, invalid credentials and provider-free dry runs.
4. Consume the qualified package through [PipeLang's registry work](https://github.com/Dockpipe-Industries/pipelang/issues/222)
   and DockPipe's bulk workflow. Preserve the existing receipt and release
   ordering contracts. Require equivalent results from standalone and workflow
   consumers before replacing the original uploader.

## Local qualification record

The [storage package](../../packages/PipeLang.Storage.S3/README.md) is a local
candidate. The SDK ships the package manager itself. The external storage
package depends on PipeServe and is unnecessary for the first restore.
DockPipe supplies product-specific plans and scoped credentials.

On Linux x64 the relocated SDK signed three fixture releases, mirrored the
registry, restored 35 files on a cold cache and zero on the offline pass.
The storage tests built against that offline graph without DockPipe. The
publisher builds using restored dependencies matched the independently
staged builds. No generated lock for the disposable registry belongs in
the official package.

The network-isolated HTTPS fixture checked request signatures, hostname
mismatch rejection, multipart completion and abort, body readback, and
current HEAD verification. DockPipe ran stable and staging runtime publication,
store publication and standalone manifest transfer. Both publisher ledgers
reached `committed`. The standalone ledger reached `verified-head`.
Dry runs did not contact the provider.

## Bulk transfer follow-up

The isolated TLS peer observed two concurrent object PUTs and two concurrent
part PUTs. A three-byte tail arrived before the 8 MiB first part. Completion
still listed the parts in order. A transient part error recovered. Persistent
failure exhausted three attempts, triggered DELETE and prevented the marker.
A successful sibling kept its receipt when a different object failed its ETag
check. Checksum verification for this compatibility path requires the updated
SDK transfer provider. The default S3 path still verifies full readback.

The DockPipe manifest adapter consumes and emits schema-1 keyed receipts.
An independent fixture checked canonical identity with reordered trusted
receipts, Unicode keys, explicit headers and relative source paths. Changed
identity or ETag failed. The test also exercised an exclusive writer and
reopening the same ledger. Earlier experimental list-based state is separate.

## Native qualification, 2026-12-18

The SDK now checks target objects and declared exports in both Darwin and
LLVM-MinGW archives. Local negative tests rejected wrong architectures,
undeclared operations and incorrect linked ABI markers.

| Check | Linux x64 | M6 macOS ARM64 | Windows 11 x64 |
| --- | --- | --- | --- |
| PipeLang TCP application | Previously qualified | Passed with the ARM64 object linked on the M6 | Passed with staged link SDK |
| Socket handoff, cancellation and timeout | Passed | Passed | Passed |
| Child execution, readiness, capture limits and cleanup | Passed | Passed | Passed |
| Bounded file I/O, lease, range read and replacement sync | Passed | Passed | Passed |
| [PipeLang receipt round trip](../../packages/PipeLang.Storage.S3/tests/ReceiptProof.pipe) | Passed | Passed | Passed |
| Schema-1 receipt identity, lease, reopen and tamper rejection | Passed | Passed | Passed |
| Storage signing, origin checks and failure handling | Passed | Passed | Passed |
| Both publishers and bulk upload against isolated HTTPS | Passed | Passed | Passed |

The M6 built the digest-checked OpenSSL 3.5.10 source in an isolated
job. Its TLS consumer passed mutual authentication, refusal of a classical
downgrade, exact and excess byte limits, and cancellation. Windows ran the
package suite against the cross-built provider, including the fixed SigV4
vector, request ordering and denial handling. The Windows uploader linked
and rejected a malformed request. These checks used no registry credentials.

The integration worktree combined all 20 open PipeLang PR heads at the
time of the run. The M6 built the SDK and all three applications with
LLVM 18.1.8 `llc`. Windows 11 ran the x64 executables cross-built with
LLVM-MinGW. Both used the SDK data helper and an isolated HTTPS peer on
`localhost:18443`. The peer verified the signed authority with its port.
TLS used the DNS name. Runtime publication wrote the release manifest before
the latest pointer. Store publication wrote the payload before the store
index. The standalone upload reached `verified-head` with four keyed receipts.
The peer observed two concurrent objects and two concurrent parts of an
8 MiB plus three byte upload. The marker followed payload verification.

The platform provider now owns bounded DNS resolution, executable lookup,
private temporary directories and retry timing. Isolated Windows workers
receive the system root from the OS for name resolution and a private path
for nested multipart workers. The process environment replacement contract
is unchanged.

Linux ran the DockPipe workflows with the relocated SDK and LLVM linker.
The build workflow reproduced the three directly built executables byte for
byte. The compiler workflow is Linux-specific. The consumer workflows and
candidate packaging run under Bash on all three hosts.

The SDK owns archive validation and linking, TCP and TLS handoff, name resolution,
process supervision, file ranges, locking and durable replacement. Qualify
these on each platform before enabling the package workflow there. Keep
provider policy in PipeLang. Run the same receipt, signed restore, concurrency,
failure and publication-order checks on each target.

## Native installation and verification

The Linux x64 publisher workflows now share a PipeLang installer in
DockPipe Packages under `workflows/package/build-publisher/assets/installer`.
The installer sits outside the downloaded bundle and has its own trusted
digest. PipeServe verified a fresh, anonymous download of the published
0.1.1 manifest and archive. The same project reopened offline. The legacy
schema admits verification only and cannot export executable paths.

The network-disabled candidate workflow built the local 0.2.0 archive,
generated its native tool lock and release lock, and verified the extracted
inventory. Both publishers installed the candidate in separate projects
and committed their synthetic plans against a loopback HTTPS peer. The tests
rejected altered manifests, archives, tool binaries and receipts, symlinks,
extra or missing files, an undeclared store, incorrect SDK and lock pins,
and a cold offline install. No release or provider credentials were used.

Linux static applications resolve DNS through the SDK-supervised host NSS
client. Direct static glibc lookup crashed while loading the host's mDNS
module. The platform stream writer passed exclusive creation, ordered chunks,
sync and stale-handle rejection on Linux x64, macOS ARM64 and Windows x64.

### Install the publisher for the current host

A release operator can build and install a target-specific candidate in a
fresh project, reuse it offline and run the verified tools from the exported
paths. Schema 2 binds the release URL and tool inventory to the host. The
legacy schema retains its original URL. Staging and promotion use SDK
filesystem operations. GNU tar on Linux and BSD tar on Windows and macOS
supply the archive listing and extraction.

Local qualification covered Linux x64, Windows 11 x64 and M6 macOS ARM64.
The M6 built from source. Windows ran cross-compiled binaries and an SDK
inventory generated by the SDK tool over the Windows runtime and data helper.
Both machines packed 0.2.0, installed the runtime and store roles, verified
the cached 0.1.1 release and ran the installed publishers and multipart
uploader against a loopback HTTPS peer. Each rejected a Linux executable.
Linux rejected a Windows executable. Each host used a fresh anonymous
download of the public 0.1.1 release and reopened it offline. The native
0.2.0 candidate used local caches only. Verification checks the installed
executables again after promotion or reuse. Removing execute permission on
Unix leaves content hashes unchanged and must still fail verification.
The executable tests use isolated projects and synthetic profiles. The DockPipe host steps select Bash, including Git Bash on Windows.
The publisher acquires an exclusive lease for the whole publication.
Windows packaging uses a shorter private staging directory and compares the
copied candidate with its staged tree before reporting success.

### Inspect and qualify an installed bulk package

The standalone manifest command accepts `status` under the existing state
lease. Status revalidates the plan, returns the keyed receipts and never
advances the ledger or contacts storage. Skip and dry-run accept only the
literal strings `true` and `false`. The publisher has its own flag contract.
Windows reports file sync and atomic replacement. Unix reports directory
sync as well.

The 0.2.0 candidate carries its own offline test script. On Linux x64, M6
macOS ARM64 and Windows x64, DockPipe discovered and executed one package
test from an extracted copy. The tests cover flags, skip, dry-run, changed
sources, state identity, worker bounds, ETag changes and exclusive access.
The candidate packaging workflow, both publisher workflows and the status
workflow ran on all three hosts. Linux ran both publisher workflows through
commit against a local HTTPS fixture. The other hosts ran the workflows
in dry-run mode and exercised installed binaries against their own HTTPS
fixtures. Each parallel upload verified four objects including a multipart
payload and a last-written marker.

The tested locks are generated in the candidate output. Both repositories
hold identical copies under `release/r2bulk-candidates/0.2.0/`, one per
target. Select the matching lock and cache explicitly. These identify the
specific offline candidates tested with the local SDK.

Keep the actual archive bytes with the generated lock. Linux repeated builds
with the same tooling matched. The container and host tar implementations
encoded the device fields differently despite identical file contents.
Repacking with another toolchain requires a new archive digest.

### Bulk test migration on 2026-12-18

The DockPipe Packages source hook runs the 27 original scenarios in
PipeLang against the installed 0.2.0 uploader. All 27 passed on each of
Linux x64, M6 macOS ARM64 and Windows 11 x64. The native candidate workflow
also ran end to end with the new gate on Linux. Its generated lock matched
the existing candidate byte for byte. The two other hosts ran the new
hook against their previously installed candidates.

The loopback TLS peer simulates 403 and 503 responses, checks request
bodies and enforces a three-worker barrier. A denied
second PUT preserves the first receipt and prevents marker publication
until restart. This exercises transfer failure. Power loss remains untested. Contention
and reopening after invalid state use actual file leases. The Windows
test checks interoperability with an existing one-byte lock file.
The native lock can cover a larger range.

Source qualification requires a separately built, pinned test executable.
The installed archive retains its independent offline smoke hook. The
source uploader, test suite, Python dependency files and discovery bridge
have been replaced. The Linux candidate workflow now generates the hosted runner
inputs. The catalog job consumes checked-in pins and requires the reviewed
Linux release assets. The local offline rehearsal reproduced the inputs,
passed the archive smoke check and ran all 27 tests through discovery.
Tampered installer, suite, test source and lock inputs failed before export.

The same preparation step checked the store and runtime in separate
Linux projects. Store, stable runtime and staging runtime generated dry-run
plans. Each consumer rejected modified publisher source. The real hosted
download, release signing and production routing remain untested.

### Runtime and store publisher migration on 2026-12-18

The expanded native suite passed on Linux x64, macOS ARM64 and Windows x64.
The 45 cases cover 27 bulk contracts, eight runtime cases and ten store
cases. The regenerated Linux suite and source hashes match across both
candidate input files. The archive lock is unchanged.

The local staging and production jobs verify the native runner and
installer before signing, then reopen the runtime offline. Isolated HTTPS
tests exercised both channel scripts and the store adapter using synthetic
credentials. Repeated runtime publication stopped at the existing catalog.
The runtime pointer was the last write. Store payloads preceded metadata.
The old Python publisher and virtual-environment bootstrap paths have been
removed from both consumers. The historical 0.1.1 producer is separate.

## Remaining release checks

Hosted publication requires independently reviewed, signed public assets
and readback of the pinned release. The native runner used locally is a
pinned CLI candidate. The public 0.1.1 lock is retained for historical
verification and cannot authorize a native publisher.

- Qualify released SDK and PipeServe artifacts before generating the official
  lock and updating the platform CI pin. The current SDK pin is a local build.
- Exercise cancellation and throughput on a representative large release.
  Verify migration with actual historical state on each platform before retiring
  the previous uploader.
- Exercise the real service before switching
  the existing release workflows. No credentials or live objects were used.
