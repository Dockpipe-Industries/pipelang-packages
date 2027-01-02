# Publishing.LuaRocks

`LuaRocksPublisher.Prepare(request, token)` returns a declarative LuaRocks 3
rockspec and a manual review plan. `Build(request, root, searchPath, token)`
uses that plan to create and check one pure Lua 5.4 archive in a fresh
private directory. Both calls are standalone PipeLang APIs using Publishing.Core.

## TestPipe example

Select `ecosystem` `luarocks`, `action` `create`, `name` `testpipe`, `version`
`1.0.0`, license `Apache-2.0` and repository
`https://github.com/Dockpipe-Industries/testpipe`. Set `description` to
`TestPipe reporting SDK`. Set `source` to the absolute local `sdk/lua`
directory, `scope` to `sdk/lua` and `files` to `["testpipe.lua"]`. Leave
`previous` and archive fields empty. The scope is the module directory
inside the upstream repository. For a root-level module, leave it empty.

A first release requires owner and name availability checks. Independently
review that the proposed `v1.0.0` tag will contain the selected file. For
`update`, supply the exact old version in `previous`, increase the stable
upstream version and review API compatibility. This adapter proposes rock
revision 1 for each new upstream version. It preserves prior releases.
Release owners handle source tagging and any separately approved submission
through [LuaRocks](https://luarocks.org/docs). Test the public version again
if it is released.

## Offline verification

Use an absolute, colon-separated trusted path containing LuaRocks 3,
Lua 5.4, `luac5.4`, zip, unzip and standard Linux utilities. Provide an empty
private build root separate from the source. The adapter stages only the
selected module, lints the generated rockspec, runs local `luarocks make`
and installs the resulting archive into a fresh consumer tree. It points
clients at a private file-only server, disables dependency resolution and
checks syntax and byte equality without executing module code. The result
is the archive filename relative to the private root. Discard the root on
failure or cancellation.

`LuaRocksTests.Entry.Run` takes a fixture source directory. Supply the
build root and tool path as the second and third arguments for the real
archive check. Linux x64 testing with LuaRocks 3.8.0 and Lua 5.4.4 produced
`testpipe-1.0.0-1.all.rock`.

For TestPipe, the Lua adapter delegates serialization to the Python driver.
Install the matching Python and native SDK separately. From a clean working
directory with absolute `SDK`, `SOURCE` and `ROOT` paths, run the example
against the installed module.

```sh
export LUA_PATH="$ROOT/client/share/lua/5.4/?.lua"
export PYTHONPATH="$SOURCE/sdk/python"
export TESTPIPE_SDK_LIBRARY="$SDK/lib/libtestpipe_sdk.so"
lua5.4 "$SOURCE/sdk/lua/example.lua"
```

The archive contains neither Python nor the native shared library. The Lua
driver writes the same report as the other SDK consumers with a final newline.
