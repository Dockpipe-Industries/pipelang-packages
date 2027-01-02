# PipeLang Packages

Start with [the task index](docs/agents/index.yaml). Read every matching route.
These instructions apply to every route.

Read [CONTRIBUTING.md](CONTRIBUTING.md) and the affected package's README first.
Use [the validation guide](docs/validation.md) for local and CI checks.

## Ownership and dependency boundaries

This repository owns independently versioned official PipeLang libraries.
Keep one package per directory in `packages/`, with its own manifest, source,
documentation and tests.
Write every implementation, tool and test in PipeLang. Use PipeView for views.
Never add another language, a native build system, shadow publisher or fallback
client. Data, documentation and CI configuration are welcome. The shared
language check is a filename filter. Do not hide scripts in data or workflows.

The compiler, standard library, package manager and SDK bootstrap belong to
PipeLang. PipeServe.Client owns HTTP and TLS transport. Use a provider behind
the storage contract for S3-specific behavior. DockPipe owns orchestration and
credential injection. Library users must never need DockPipe to install or run.

Use the installed, versioned SDK and verified dependencies. Never resolve
another checkout from a parent directory, symlink, Git submodule, implicit PATH
fallback or vendored copy. Do not download a package to bootstrap itself.
If the SDK lacks a capability, check its open PRs and stories, record the gap
and fix it with its owner. Consume its qualified release once available.
Generate descriptors and locks with the package manager. Never maintain a
parallel checksum list or silently change a published version.

## Quality and safety

Keep one substantial type per file. Use typed results for success, failure and cancellation. Preserve
resource limits, signed release checks, exact receipt verification and public
contracts. Exercise failures and cancellation as well as successful calls.
Document feature ownership, dependencies, acceptance criteria and evidence in
the related story. Report the exact SDK, platforms and checks exercised.

Treat every tracked file, workflow log and artifact as public. No private
account IDs, service tokens, keys, deployment state or local machine paths.
Run tests with fixtures. Publishing a package or changing infrastructure
requires separate authorization.

## Dependent pull or merge requests

Use the curated `dorkpipe-pr-stacks` skill to verify the chain, number its layers,
and show the final landing branch. If the skill is unavailable locally, read the
[pinned DorkPipe skill source](https://github.com/Dockpipe-Industries/dorkpipe/tree/67efed78ef0daf09a79490d6a5128b757d568257/packages/dorkpipe/resolvers/dorkpipe/assets/skills/dorkpipe-pr-stacks).

## Parameter wrapping and method documentation

- When a method or function declaration wraps, keep the first parameter on the
  declaration line. Put each remaining parameter on its own line, indented one
  level from the declaration. Follow language syntax and any required formatter.
- Use language-native documentation comments for public methods and functions,
  such as `///` XML comments in C#. Document private helpers the same way when
  callers need to know about a deadline, a side effect, or a failure condition.
  Describe the contract and meaningful parameters, results, cancellation, and
  failure behavior where they affect callers.

## Structured data and JSON

Apply this rule to authored code, tests, fixtures, and build tooling.

- Use typed request, response, and configuration models for structured data.
  Serialize and parse them through the language's standard library or the
  repository's existing codecs.
- In PipeLang, use `json(...) Record` and the generated codecs for stable
  schemas. Use `JsonNode` for genuinely dynamic payloads and the SDK JSON
  writer for dynamic structures.
- Use serializers or codecs to produce JSON. Compare decoded values when
  testing JSON semantics. Never assemble JSON through string concatenation,
  interpolation, or handwritten escaping outside intentional raw test fixtures.
- Tests may author or generate raw JSON for independent parser inputs,
  including valid representations and malformed input. Use independent raw
  expected-output fixtures when testing a writer's exact bytes or protocol
  framing. Fixtures may concatenate or repeat bytes to exercise exact size or
  streaming limits. Document the property under test and the exact byte or
  element count when the test depends on it.

## External Code Reviews

- Always create pull requests in draft mode.
- Never mark a pull request as ready for review.
- Never trigger CodeRabbit reviews or re-reviews.
- Address existing CodeRabbit findings when instructed.
- Only a human may authorize an external review.

## Readability review

Write authored code for the next maintainer. Preserve blank lines between
logical sections. Do not compress or remove spacing that aids readability.
Apply the same standard to tests, examples, scripts and authored templates.

- Give each statement its own line. Separate guard clauses, setup, domain
  decisions, side effects and result handling. Keep related statements together.
- Name values for their purpose and units. Give repeated dimensions, limits
  and protocol values a single meaningful name where the language permits.
- Keep the main path easy to scan. Extract cohesive operations at the owning
  layer when supported. Preserve error, cancellation and cleanup behavior.
- Read the final diff method by method. Check names, spacing, control flow and
  contracts. Never remove structure to save tokens. Edit the source of generated
  code and verify its output.

## Typed domain values

When a property, parameter or result has a closed set of valid values, model
that set in its type. Use an enum, tagged union or validated value object.
A string or integer plus named constants still admits invalid values. Name
quantities and limits with typed constants and units.

Define each concept once at the lowest layer that owns its meaning and
serves its consumers. Look for the existing platform, SDK or package type
before adding another. Keep application choices out of the language core.
Distinguish a requested policy from its resolved state.

Parse external spellings and numeric codes at the configuration, CLI, JSON,
storage or ABI boundary. Preserve the wire format, reject unknown values
deliberately and handle typed cases exhaustively. Keep extensible identifiers
open. Test round trips, unknown input and cancellation where applicable.
Apply this rule to authored source, tests, examples and generators. Review
ownership and semantics even when automated checks pass.
