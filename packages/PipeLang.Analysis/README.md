# PipeLang.Analysis

Version 0.1.1 provides bounded location selection and revision checks for
semantic evidence. Import `PipeLang.Analysis` with the SDK library
`PipeLang.Json`. No language server, editor, model provider or Dockpipe
installation is required.

## Use the library

- `Analysis.Select` filters exact symbols, groups citations, removes duplicates
  in input order and applies the result limit. Use zero-based UTF-16 positions
  relative to an authorized workspace. Pass at most 32 candidates per batch.
  Start with an empty seen string and count zero. Carry forward the opaque
  seen value, accepted count and truncation flag for the same query only.
  Indices address the current batch. Stop when Full is true. Reaching the
  count limit sets Full even on an exact fit. An exact fit alone does not
  set Truncated. A new distinct identity that
  would exceed the 262,144-byte continuation limit sets Full and Truncated
  without emitting its index. The returned state stays valid for replay.
  Duplicate identities do not consume more space.
- `Analysis.Combine` joins definition and reference locations. Select a bound
  from 1 to 16. Invalid positions and excessive inputs return a failure.
- `Analysis.Resolve` checks the caller's root, snapshot pin and selected files.
  Stale, partial and unavailable evidence are distinct. References alone
  cannot establish callers, tests or exhaustive coverage.

The host owns access checks, canonical paths, compiler configuration, provider
execution and snapshot attestation. Keep private file and symbol names out
of logs. Discard continuation state when a query ends.

## Consumer check

Use the SDK to verify the source descriptor and its inventory at the
chosen revision. Add the descriptor and PipeLang.Json to the consumer's
source libraries. For example, `Analysis.Valid(Location(2, "src/file.pipe", 3))`
accepts a workspace-relative location. Build `tests/AnalysisCases.pipe`
as a separate project with entry `AnalysisTests.AnalysisCases.Run`.
It checks duplicate handling, invalid paths, revision changes and partial
evidence. Propagate cancellation from the caller's token.

See NOTICE for the origin of the selection behavior.
