# Publishing.PyPI

Build and locally install a pure Python wheel from selected modules using
standalone PipeLang. Use the pinned SDK and Publishing.Core from
[pipelang.json](pipelang.json). No uploader or credential is involved.

## Try a TestPipe candidate

Import `Publishing.Core` and `Publishing.PyPI`. Set `source` to the absolute
TestPipe `sdk/python` directory. Use an empty private absolute workspace for
`root` and a colon-separated list of trusted absolute tool directories for
`tools`. The Linux environment needs Python 3 with pip, setuptools 59 or later
and wheel installed before the build.

```pipelang
var files = List<string>.Empty();
files.Add("testpipe.py");
files.Add("testpipe_native.py");
var request = ReleaseRequest(1, Ecosystem.PyPI, ReleaseAction.Create, "testpipe", "0.1.0", "",
    "https://github.com/Dockpipe-Industries/testpipe", "Report test results through TestPipe.",
    "Apache-2.0", source, "", "", "", "", files);
var preview = try PyPIPublisher.Prepare(request, token);
string archive = try PyPIPublisher.Build(request, root, tools, token);
```

For an update supply `update`, the new stable version and the verified
previous version. The builder makes no registry lookup. Keep scope and
archive fields empty. Use lowercase distribution segments beginning with
letters and separated by hyphens. Select 1–128 top-level Python modules,
each at most 16 MiB. Use a single-line description without percent signs.
Package directories, setup scripts and extensions are outside this profile.

The preview supplies `pyproject.toml` and `setup.cfg`. The builder stages only
the selected modules, calls pip with indexes, downloads of build dependencies
and dependency resolution disabled, then installs the local wheel into
`client/`. Each invocation has a two-minute limit. Inspect the wheel under
the workspace root. The installed files must match the staged modules.
Discard incomplete workspaces on failure or cancellation.

## Tests and release review

Compile [Entry.pipe](tests/Entry.pipe) as `PyPITests.Entry.Run`. Run without
arguments for the metadata checks. Supply `source`, `root` and `tools` for
the actual TestPipe build and install. Test from outside the checkout with
the installed `client/` on the Python search path. The `testpipe` module
emits standalone reports. The `testpipe_native` bridge needs an absolute
`TESTPIPE_SDK_LIBRARY` for the matching native SDK, distributed separately.

Verify the normalized name and project ownership before considering a
release. Review the source distribution, supported Python versions,
dependency declarations and native prerequisites, then test the real
consumer. Publication requires a separate owner decision and a clean
readback check. The local artifact is a wheel only.
