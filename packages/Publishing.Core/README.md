# Publishing.Core

Schema 1 is a local preparation request. Use a new stable version for updates.
The caller supplies absolute, reviewed source paths. No credentials are accepted.

Use ReleaseRequest schema 1 for a create or update. ReleasePolicy validates
the operation and version transition. ReviewPolicy.Review combines the
request and plan into a Result with a RegistryReview or PublishingError,
including cancellation. These APIs describe prerequisites and never accept
tokens or contact registries. See [the guide](../../docs/features/publishing.md).

Use `Ecosystem` and `ReleaseAction` for standalone requests. Schema 1 keeps
the original lowercase strings. Call `ReleaseWire.Read` on the input bytes or pass
a decoded schema document to `ReleaseWire.Decode` before invoking policy. Unknown values fail at
this boundary. Existing source consumers of the development candidate must
replace string constructor arguments with enum members.
