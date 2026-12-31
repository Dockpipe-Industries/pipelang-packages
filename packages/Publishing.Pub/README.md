# Publishing.Pub

Install the SDK pinned in [pipelang.json](pipelang.json) and restore
`Publishing.Core@0.1.0` from a trusted registry. Import `Publishing.Core`
and this package. The [test application](tests/Entry.pipe) demonstrates a
complete schema 1 request. Use a stable three-part version and an absolute
source directory. A cancelled token propagates as cancellation. Preparation
returns metadata in memory and requires no DockPipe installation or credentials.

```pipelang
var plan = try PubPublisher.Prepare(request, token);
string draft = plan.files.At(0).content;
```

Use ecosystem `pub`, a lower-case Dart package identifier and an empty
scope. The generated `pubspec.yaml` uses JSON syntax accepted by YAML,
with `publish_to` disabled and a proposed Dart 3 SDK constraint. Merge
reviewed fields into a scratch copy, retaining existing dependencies,
SDK bounds and project settings. Check `lib/`, README, CHANGELOG, LICENSE
and the ignored files. Run `PubTests.Entry.Main` to check the typed
metadata, version transitions and name restrictions.

The inspected TestPipe SDK has no Dart binding. The `sample_reports`
fixture demonstrates package metadata only. A future TestPipe Dart
package needs a real library, documented native dependencies and consumer
tests before release. See the [pubspec reference](https://dart.dev/tools/pub/pubspec).

For `create`, leave `previous` empty and confirm the first uploader and
intended verified publisher. For `update`, supply the previous version,
verify publisher membership and review compatibility. Run Dart analysis
and tests locally. For a separately approved public candidate, inspect
the file list with `dart pub publish --dry-run` before any submission.
See [Dart publishing and permissions](https://dart.dev/tools/pub/publishing).
