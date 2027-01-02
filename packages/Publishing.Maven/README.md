# Publishing.Maven

Install the SDK pinned in [pipelang.json](pipelang.json) and restore
`Publishing.Core@0.1.0` from a trusted registry. Import `Publishing.Core`
and this package. The [test application](tests/Entry.pipe) demonstrates a
complete schema 1 request. Use a stable three-part version and an absolute
source directory. A cancelled token propagates as cancellation. Preparation
returns metadata in memory and requires no DockPipe installation or credentials.

```pipelang
var plan = try MavenPublisher.Prepare(request, token);
string pom = plan.files.At(0).content;
```

Set `ecosystem` to `maven`, `scope` to a reverse-domain groupId and `name`
to the artifactId. Use the project's GitHub repository URL. The proposed
`pom.xml` includes JAR coordinates, license, SCM and a developer inferred
from the repository owner. Verify attribution and merge metadata into a
clean project copy while preserving compiler and dependency settings.
Run `MavenTests.Entry.Main` to check metadata, XML escaping and rejection cases.

For TestPipe, use `sdk/java` with JDK 22 or later. The Java package
`com.dockpipe.testpipe` suggests `com.dockpipe:testpipe` as a candidate.
Confirm control of the namespace independently. Map the library's `src`
directory to the Maven source root, keeping Example.java outside the JAR.
Test the resulting JAR with native access enabled and the matching
TestPipe shared library. Kotlin consumers can then use the Java artifact.

For `create`, leave `previous` empty and [verify the namespace](https://central.sonatype.org/register/namespace/).
For `update`, identify the previous stable version under the same
coordinates, compare public APIs and increment the version. Review
[Central requirements](https://central.sonatype.org/publish/requirements/)
including binary, source and Javadoc JARs, checksums and signatures.
Use a prepared local Maven cache for offline verification. The planner
only drafts the POM. Follow the [Central Portal guide](https://central.sonatype.org/publish/publish-portal-maven/)
for separately authorized delivery.
