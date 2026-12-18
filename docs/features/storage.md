# Standalone storage and publishing

## Feature

A PipeLang developer can transfer and verify immutable objects without
installing DockPipe. A DockPipe workflow can call the same library with a
scoped service identity. The package manager can restore public packages
over HTTPS without installing the S3 provider or contacting a private API.

## Dependency order

1. Qualify the outbound [PipeServe client](https://github.com/Dockpipe-Industries/pipeserve/issues/17)
   and its [independent distribution](https://github.com/Dockpipe-Industries/pipeserve/issues/34).
   The installed SDK must bootstrap offline without fetching its own transport.
2. Define a provider-independent storage API and test it with a local provider.
   Confirm bounded streaming, cancellation, durable progress and clean retry.
3. Implement S3-compatible storage through the client. Preserve request budgets,
   multipart integrity, conflicting-object rejection, conditional writes,
   trusted receipts and current remote verification. Test interrupted uploads,
   changed metadata, invalid credentials and provider-free dry runs.
4. Consume the qualified package through [PipeLang's registry work](https://github.com/Dockpipe-Industries/pipelang/issues/222)
   and DockPipe's bulk workflow. Preserve the existing receipt and release
   ordering contracts. Require equivalent results from standalone and workflow
   consumers before replacing the original uploader.

These are planned acceptance criteria. No package is released by this feature record.
