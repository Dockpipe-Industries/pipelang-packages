# Publishing.CRAN

Use this standalone PipeLang package to prepare an R source archive and run
a local check. It depends on Publishing.Core and the SDK libraries listed
in [pipelang.json](pipelang.json). It has no credential or upload operation.

## Prepare an initial release

Import `Publishing.Core` and `Publishing.CRAN`. In this TestPipe example,
`source` is the absolute path to the SDK's `sdk/r` directory, `root` is a
fresh, private, absolute output directory and `tools` is a colon-separated
list of absolute directories containing R and trusted system utilities.

```pipelang
var files = List<string>.Empty();
files.Add("testpipe.R");
var request = ReleaseRequest(1, Ecosystem.CRAN, ReleaseAction.Create, "testpipe", "0.1.0", "",
    "https://github.com/Dockpipe-Industries/testpipe",
    "Collect test results and evidence with the TestPipe SDK.", "Apache-2.0",
    source, "", "", "", "testpipe_report", files);
var preview = try CRANPublisher.Prepare(request, token);
string archive = try CRANPublisher.Build(request, root, tools, token);
```

For an update use `update`, the next stable version and the previously
released version. The caller supplies the baseline. No registry lookup occurs.

This profile accepts 1–128 selected top-level `.R` files up to 16 MiB each,
one exported function in `scope`, and Apache-2.0, GPL-2 or GPL-3. The
description must be a single paragraph without Rd markup. The preview
contains DESCRIPTION, NAMESPACE and a minimal help page. Build runs
`R CMD build` and `R CMD check --no-manual` and requires an OK check log.
Each process has two minutes and 64 KiB each for stdout and stderr. Use
reviewed sources and an isolated, offline Linux host. R checks can execute
package code. Discard partial artifacts after cancellation or failure.

## Test and review

Compile [the test entry](tests/Entry.pipe) as `CRANTests.Entry.Run`. Run
without arguments for metadata checks or pass the source directory, private
output directory and executable search path for the actual archive check.
Inspect `testpipe.Rcheck/00check.log`. Install the generated archive into a
fresh library and run the TestPipe example with the installed package.

The TestPipe wrapper calls Python's `testpipe_native` module and requires a
matching native library selected by `TESTPIPE_SDK_LIBRARY`. The R archive
does not include them. Provide Python 3, its module search path and that
absolute library path separately. Document system requirements, handle missing
components and test the complete installed consumer before release.

The placeholder author and `maintainer@example.invalid` are for local testing.
Replace them with approved details. Review the title, license and documentation,
add real usage and examples and run the full checks in
[Writing R Extensions](https://cran.r-project.org/doc/manuals/r-release/R-exts.html).
Review reverse dependencies for updates. Follow the
[CRAN policy](https://cran.r-project.org/web/packages/policies.html) for
`R CMD check --as-cran` and submission. Only an authorized maintainer should
use the [submission form](https://cran.r-project.org/submit.html) and confirm
the email after review.
