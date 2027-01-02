# Publishing.RubyGems

This standalone PipeLang library prepares a pure Ruby gem, builds it with the
installed RubyGems tools and verifies a local installation. It has no push
operation. Use the SDK and Publishing.Core listed in [pipelang.json](pipelang.json).

## Try a TestPipe candidate

Import `Publishing.Core` and `Publishing.RubyGems`. Supply the absolute
TestPipe `sdk/ruby` directory as `source`, an empty private absolute directory
as `root` and a colon-separated search path of trusted absolute directories
containing `ruby`, `gem` and system tools as `tools`.

```pipelang
var files = List<string>.Empty();
files.Add("testpipe.rb");
var request = ReleaseRequest(1, Ecosystem.RubyGems, ReleaseAction.Create, "testpipe", "0.1.0", "",
    "https://github.com/Dockpipe-Industries/testpipe", "Report test results through TestPipe.",
    "Apache-2.0", source, "", "", "", "", files);
var preview = try RubyGemsPublisher.Prepare(request, token);
string archive = try RubyGemsPublisher.Build(request, root, tools, token);
```

For an update set the action to `update` and supply the last released version
after the new version. Check the baseline separately. The library makes no
registry lookup. Keep scope and all archive fields empty. Select 1–128
top-level `.rb` files, each at most 16 MiB. Use a single-line description
without single quotes or backslashes. RubyGems reads a gemspec, so the
publisher produces only fixed declarations with literal metadata and file
names. It never reads an existing gemspec or adds hooks.

The Linux builder runs `gem build` then `gem install --local` with a private
home and no user gem configuration. Each tool has a two-minute deadline.
Inspect the gem in the workspace root and the installation in `client/gems/`.
Each installed source must match the staged bytes. Discard incomplete
workspaces on failure or cancellation.

## Tests and release review

Compile [Entry.pipe](tests/Entry.pipe) as `RubyGemsTests.Entry.Run`. With
no arguments it checks metadata and bad requests. With the three arguments
`source`, `root` and `tools`, it also builds the TestPipe fixture and checks
a fresh local installation. Run the Ruby consumer with the installed gem
and an absolute `TESTPIPE_SDK_LIBRARY` pointing to the matching native SDK.
Ruby 3 and Fiddle are required for TestPipe. The gem contains Ruby sources
only and cannot supply that native library.

Replace the local author placeholder with reviewed ownership data, specify
runtime and dependency requirements and test the intended Ruby versions.
The owner must confirm the name, review changes since the previous version,
approve any release and verify a clean installation afterward. Build and
install checks grant no authority to publish.
