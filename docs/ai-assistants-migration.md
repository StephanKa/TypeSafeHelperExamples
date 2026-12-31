# AI Assistant Bootstrap Update

The manifest tracks the latest tagged assistant-bootstrap baseline, `v0.21`, in
[`bootstrap-manifest.json`](../bootstrap-manifest.json). The project also
manually adopts selected guidance from untagged checkout commit
`46aae263fb2e179af0309d587d347c5a678d6fa1`. The update adopts
current agent definitions, instructions, skills, prompts, the
`cpp-example-project` profile guide, and documentation starters. Project-specific
content was retained when local and upstream edits overlapped; those files remain
marked `customized` in the manifest.

## What Was Added

- Specialist roles for ADRs, API/ABI compatibility, CMake packaging,
  concurrency, documentation, modernization, QEMU, requirements, safety
  compliance, and static-analysis triage. The complete roster is in
  [`AGENTS.md`](../AGENTS.md).
- Workflows for bootstrap adoption and updates, bug fixes, CMake CPS/SBOM,
  documentation changes, implementation and requirements reviews, release
  readiness, and EARS requirements.
- The previous `adopt-bootstrap` and `update-bootstrap` skill names remain as
  explicit compatibility aliases to the canonical `bootstrap-adopt` and
  `bootstrap-update` skills.
- A domain-model instruction and updated shared policy, agent-context, build,
  documentation, and C++ profile guidance.
- Optional documentation starters in [`templates/docs/`](../templates/docs/).
- The optional `architecture-spec` skill and its standard-library checker. This
  was adopted manually without the `quality` category, quality-scale files, or
  GitHub/GitLab CI examples.
- Commit-traceability guidance was merged from the untagged snapshot; the
  checker, local hook, policy, regression tests, and GitHub/GitLab CI gates are
  now adopted. The bootstrap manifest remains pinned to the latest tagged
  baseline because these files came from an untagged commit.

## Using The New Starters

The files under `templates/docs/` are examples, not project facts or approved
requirements. Adapt them to the project before use. The profile assumptions and
import guidance are documented in
[`profiles/cpp-example-project/README.md`](../profiles/cpp-example-project/README.md).

Skills that need local helpers include them in their own directories.
Bootstrap catalog, audit, and sync utilities are not copied into this consumer
repository; use a reviewed bootstrap checkout when planning a future update.

The architecture specification is opt-in. No project architecture spec or
approval record is created by adopting the skill; the project owner must decide
the component boundaries and approve the exact spec before it is treated as
authoritative. The dependency checker also requires configured CMake File API
and `compile_commands.json` evidence.

Commit traceability is enabled in this project using
[`docs/requirements.md`](requirements.md) and
[`docs/change-requests.md`](change-requests.md). All existing requirement
statuses remain `Proposed`; implementation and mixed commits therefore require
an applicable requirement to be explicitly approved first. The approved
`ENG-TRACE-001` exception is intended only for the initial gate-adoption
commit. The checker cannot enforce one-time or semantic use; reviewers must
reject reuse.

## Future Updates

Before an update, check the manifest's baseline and selected categories. Run the
bootstrap sync tool's `status` and `update --dry-run` from the reviewed bootstrap
checkout, inspect every report and `.upstream` sidecar, then merge customized
files without replacing project-specific rules. Advance per-file baselines only
after each merge is reviewed. Run the project's documented checks after
updating assistant context.
