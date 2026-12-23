# Package changes

Identify the importing application, owning package and public contract in the
issue. Read the package README and check for existing SDK or library support.
For a new library, start with the smallest documented example an independent
consumer can run. Keep optional providers out of the default dependency graph.

Use PipeLang for implementation, examples, tools and tests, and PipeView for
views. Keep fixtures inert. Use checked XML documentation on public methods.
Test a successful call, a rejected input and cancellation before publication.
Check that callers can distinguish these outcomes and retain typed errors.

For a dependency change, exercise a clean install and a warm offline restore
outside the checkout. Reject a modified artifact. Record the pinned SDK,
commands, supported platforms, compatibility impact and any untested paths.
Keep registry publication separate from qualification.
