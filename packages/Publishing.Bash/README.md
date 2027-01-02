# Publishing.Bash

Use `BashPublisher.Prepare(request, token)` to generate bash-release.json and
a human release checklist. Use `Build(request, root, searchPath, token)` with
a new private directory and a colon-separated absolute tool path on Linux.
The package uses the shared Publishing.Core library and a local toolchain
with Bash, GNU tar, gzip, cmp, find and coreutils. It packs only the selected
library and checks the archive listing, extraction, byte equality and Bash
syntax. It never sources the library or uploads an archive.

## TestPipe

Set `ecosystem` to `bash`, `name` to `testpipe`, `version` to `1.0.0`,
`source` to the absolute `sdk/shell` directory and `files` to
`["testpipe.sh"]`. Supply TestPipe's repository, description and license.
Leave scope and archive inputs empty. For `create`, leave `previous` empty.
For `update`, supply the previous version, increment the version and review
function and dependency changes.

`BashTests.Entry.Run` accepts the source path and, for an archive check,
the empty output directory and tool path. The first candidate contains only
`testpipe.sh` in `testpipe-bash-1.0.0.tar.gz`. Its Python driver, native SDK
and external tools are separate dependencies. For a trusted consumer test,
set `SOURCE`, `SDK` and `ROOT` to the checkout, installed native SDK and
successful build directory. In a clean working directory run the example
beside the extracted script.

```sh
tar -xzf "$ROOT/testpipe-bash-1.0.0.tar.gz"
cp "$SOURCE/sdk/shell/example.sh" .
export PYTHONPATH="$SOURCE/sdk/python"
export TESTPIPE_SDK_LIBRARY="$SDK/lib/libtestpipe_sdk.so"
bash example.sh
```

Verify the report and archive checksum before asking the release owner to
consider distribution. Discard the workspace on failure or cancellation.
