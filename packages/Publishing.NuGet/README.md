# Publishing.NuGet

Install the SDK pinned in [pipelang.json](pipelang.json) and restore
`Publishing.Core@0.1.0` from a trusted registry. Import `Publishing.Core`
and this package. The [test application](tests/Entry.pipe) demonstrates a
complete schema 1 request. Use a stable three-part version and an absolute
source directory. A cancelled token propagates as cancellation. Preparation
returns metadata in memory and requires no DockPipe installation or credentials.

```pipelang
var plan = try NuGetPublisher.Prepare(request, token);
string filename = try NuGetPublisher.Build(request, directory, searchPath, token);
```

## Prepare and verify

Use ecosystem `nuget` and a unique list of 1–128 top-level C# files.
The package ID comes from `name`. By default the assembly name and root
namespace use that ID. To override them set `scope`. The schema 1 target in
`sdk-release.json` includes this optional field only for an override and
uses the last source directory component. Place the manifest beside that
directory in a clean copy for an optional SDK dry run.

For TestPipe, select `sdk/csharp/TestPipe`, set `name` to `DockPipe.TestPipe`
and `scope` to `TestPipe`. Select `Native.cs`, `Outcome.cs`, `Report.cs`,
`ReportHandle.cs` and `TestPipeException.cs`. At version 1.0.0 the resulting
`DockPipe.TestPipe.1.0.0.nupkg` provides `lib/net8.0/TestPipe.dll`.
Consumers reference `DockPipe.TestPipe` and keep `using TestPipe;`.

Build on Linux with .NET SDK 8, its reference packs, GNU coreutils,
findutils, cmp and unzip. Use a fresh empty private directory and supply a
colon-separated trusted absolute executable search path. The builder
copies only regular, nonempty, selected inputs up to 16 MiB each into a
generated .NET 8 project. It ignores upstream project files. It packs to a
temporary feed, checks the package ID and version, builds a consumer from
the local feed and compares the installed assembly with the archive. The
verified basename is returned only after these checks. Discard all scratch
state on error. Test the native SDK library separately.

Run `NuGetTests.Entry.Main` without arguments for metadata tests or with
a request JSON path, empty workspace and search path for a real build.

## Maintainer review

For `create` leave `previous` empty. Check ID availability, any prefix
reservation and the intended NuGet.org owner. For `update` supply the earlier
stable version, verify owner access and compare public APIs and release notes.
Inspect the final package metadata, license and native prerequisites.
The builder creates a local candidate only. Follow the
[NuGet publishing guide](https://learn.microsoft.com/en-us/nuget/nuget-org/publish-a-package)
for a separately approved release.

The isolated consumer appends `.LocalConsumer` to its package and assembly
identities. This keeps the smoke test independent even if the package is
named `Sdk`, the same as the generated project file. A candidate with
`name` set to `Sdk` and `scope` set to `TestPipe` must still install
`TestPipe.dll` from the local feed.
