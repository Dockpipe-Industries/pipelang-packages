# Preparing a release offline

Import Publishing.Core and the ecosystem package. No workflow host is required.
Start with [the NuGet example](../../packages/Publishing.NuGet/tests/Entry.pipe).
Construct a ReleaseRequest with an absolute source directory and call the
publisher's Prepare method. Pass the successful plan and request to
ReviewPolicy.Review for typed registration, authentication and update guidance.
Check cancellation separately from failure before using the returned value.
ReleasePlan contains files in memory. The caller chooses where to write them.

For a first release set action to create and previous to an empty string.
For an update supply the prior stable three-part version and a strictly newer
one. This checks the caller's snapshot only. Verify availability, rights,
namespaces, signing and registry history separately. There is no authenticated
registry client, remote tag operation, release upload or automatic enrollment.

| Packages | Local output |
| --- | --- |
| NuGet, Npm, PyPI, RubyGems | Candidate packages and consumer checks |
| SwiftPM, Composer | Tagged Git bundles with root manifests and clean local clients |
| LuaRocks, CRAN | Local rock and R source package with checks |
| Bash, PipeLang | Local release archive and unsigned SDK package respectively |
| Cargo, Go, Maven, Pub | Maintainer metadata and next steps, no aggregate archive build |
| Conan, Vcpkg | Recipe or port proposal for upstream review |

See [validation](../validation.md) for pinned SDK verification, offline tests
and the Linux x64 driver build. During development the build resolves the
complete graph against descriptors packed from this revision. The libraries
are not yet published to a registry. Verify the source commit and driver
digest out of band before delegating execution.

Only use trusted source trees, tools and manifests. A package build or local
consumer may execute project code. Use an isolated, network-disabled worker
without credentials for untrusted inputs. Host CLI invocations do not provide
a sandbox. Runtime and source evaluation budgets apply even to valid JSON.
Split large manifests if the SDK reports exhaustion. Failed jobs must not
be treated as evidence of a release.
