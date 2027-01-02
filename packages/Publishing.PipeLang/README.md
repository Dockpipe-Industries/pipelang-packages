# Publishing.PipeLang

Prepare a dependency-free PipeLang source package for review with
`PipeLangPublisher.Prepare(request, token)`. The preview uses the installed
`PipeLang.Packages` metadata codec, requires no registry and writes no files.
The caller receives the README and release metadata that the SDK will generate.

Use `Publishing.Core@0.1.0` and the SDK imports in
[pipelang.json](pipelang.json). Build a standalone application with a
verified SDK that includes the package client. DockPipe is optional.

## Example

```pipelang
var files = List<string>.Empty();
files.Add("Temperature.pipe");
var request = ReleaseRequest(1, Ecosystem.PipeLang, ReleaseAction.Create, "Example.Temperature", "0.1.0", "",
    "https://example.org/temperature", "Temperature conversions", "MIT", source,
    "", "", "", "team", files);
var plan = try PipeLangPublisher.Prepare(request, token);
```

Use an absolute reviewed source directory and 1–128 relative source paths.
PipeLang checks portable names, parent directories and case collisions.
Use `scope` for the publisher and author label. An update requires
`action = "update"`, the exact previous version and a higher stable version.
The caller supplies that baseline. The package makes no registry query.
The intended channel is pipelang-production. Only the authorized publisher
can sign an official release. A dry run grants no publishing rights.

## Local packaging

Stage the selected physical files under `src/` in a fresh private project.
Call `PipeLangPublisher.Pack(request, client, directory, token)` with the
absolute executable path in the verified SDK and the absolute path to that
project. Leave the preview files outside the project. The client runs
`package init` and `package pack` there using literal arguments with a
two-minute limit for each command. It generates the project manifest,
empty dependency lock, README, source descriptor, metadata and unsigned
release row. No command signs or delivers the package. Discard the staging
directory after any failure or cancellation.

## Tests

Compile [Entry.pipe](tests/Entry.pipe) as `PipeLangTests.Entry.Run` against
the verified Core and publisher descriptors. Run without arguments for
preview checks, including update ordering, typed metadata and invalid files.
Supply a cancelled token to check cancellation propagation. For the additional
local pack test pass the absolute SDK client and an unused private directory
containing TestPipe's CampaignPolicy.pipe, Report.pipe and Thermal.pipe under
`src/`. The test also checks that the client refuses a repeated initialization.
