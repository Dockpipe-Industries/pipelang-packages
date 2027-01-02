# Publishing.Vcpkg

Call `VcpkgPublisher.Prepare(request, token)` with the verified
`Publishing.Core` dependency and the SDK imports in the manifest.
Select `vcpkg`, a shared CMake source directory, a lowercase port name and
`Package::target` scope. Supply a public HTTPS archive URL and its exact
lowercase SHA-512. Leave files empty. The adapter checks local source layout
and digest format. It never downloads or verifies remote bytes.

For TestPipe, export the generated `translated` source tree following its
SDK build instructions. Copy it to a new staging directory and add TestPipe's
LICENSE alongside CMakeLists.txt and testpipe.h. Keep the third-party notices
and archive the complete tree under a single directory. Use that source
directory, port `testpipe`, scope `TestPipe::testpipe_sdk` and the matching
release version. The installed platform binary kit lacks the source build.

For `create`, review the proposed vcpkg.json and usage file under
`ports/<name>`. For `update`, compare with the previous version and retain
features, patches and constraints while resetting port-version for the new
upstream version. Keep port-source.json outside the port. Independently verify
the archive identity before integrating it into a maintainer-owned portfile
with dynamic linkage, CMake configuration and installation, config fixup,
debug cleanup and license installation. Format the manifest, install an
overlay and test a real consumer on each supported triplet. After approval,
have the maintainer generate version records from the recorded port tree
with `vcpkg x-add-version <name>`. Review the baseline and versions changes
before proposing a draft contribution.

See [packaging a library](https://learn.microsoft.com/en-us/vcpkg/get_started/get-started-packaging)
and [adding a registry port](https://learn.microsoft.com/en-us/vcpkg/get_started/get-started-adding-to-registry).
The test entry takes an empty writable fixture directory as its first argument.
