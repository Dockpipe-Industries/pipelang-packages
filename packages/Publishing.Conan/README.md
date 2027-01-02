# Publishing.Conan

Call `ConanPublisher.Prepare(request, token)` with the verified
`Publishing.Core` dependency and the SDK imports in the manifest.
Select `conan`, a shared CMake source directory, a lowercase library name
and `Package::target` scope. Supply the HTTPS source archive URL and the
lowercase SHA-256 of its final bytes. Leave files empty. The adapter performs
bounded layout checks and validates the digest format. Independently verify
the archive and its contents. No download or registry operation is performed.

For TestPipe, export the generated `translated` source tree following its
SDK build instructions. In a disposable copy add TestPipe's LICENSE at the
root alongside CMakeLists.txt and testpipe.h. Keep third-party notices.
Archive that complete tree with one top-level directory. Select the staged
directory, name `testpipe`, scope `TestPipe::testpipe_sdk` and matching
release version. The platform-specific installed binary kit cannot substitute
for this source release.

For `create`, the plan proposes config.yml and all/conandata.yml under
`recipes/<name>`. Check inclusion criteria. Start from the current shared
library template. For `update`, supply the previous version and merge both
`.addition` fragments into the existing mappings without losing prior versions.
Review the recipe's pinned source, CMake installation, license handling and
target properties. Build a real API consumer in test_package, run
`conan create . --version=<version>` from the all directory for each supported
profile, then seek owner approval for a draft contribution. The recipe,
consumer and registry submission stay with the maintainer.

See [ConanCenter contributions](https://github.com/conan-io/conan-center-index/blob/master/docs/adding_packages/README.md)
and [testing Conan packages](https://docs.conan.io/2/tutorial/creating_packages/test_conan_packages.html).
The test entry takes an empty writable fixture directory as its first argument.
