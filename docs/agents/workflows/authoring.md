# Changing CI or agent guidance

Read the caller and the reusable workflow at its pinned revision. Keep setup
and validation in CI. Implement new tools and tests in PipeLang. Pin external
actions by full commit and preserve read-only checkout and runner boundaries.

Keep the required job names aligned with the rules on dev, staging and master.
Verify that a failing shared policy fails the required source policy. Exercise
an ordinary pull request and check the change classifier before relying on a
skipped matrix. A source archive is evidence of packaging only.

For guidance changes, add a task and repository-relative Markdown paths to
the index. Keep links to canonical instructions. Test a missing document and
a duplicate task alongside the valid index. Record which checks ran locally
and which ran on GitHub in the draft pull request.
