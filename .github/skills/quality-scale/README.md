# Optional Quality Scale

The scale is an evidence framework for one consuming C++ repository. Its cumulative tiers are Bronze, Silver, Gold, and Platinum. A tier is a project claim, not a certification or guarantee. For the motivation, gate diagrams, and result and exit-code tables, see `doc/quality-scale.md` in the bootstrap repository; it is not installed by the `quality` category.

The model draws inspiration from Home Assistant's [quality-scale validator](https://github.com/home-assistant/core/blob/d2fb4baf185894e9c8cf76c57e66ad7e0bf9a28b/script/hassfest/quality_scale.py) and [verification skill](https://github.com/home-assistant/core/blob/d2fb4baf185894e9c8cf76c57e66ad7e0bf9a28b/.claude/skills/ha-quality-scale-verify/SKILL.md). It is adapted for projects with different C++ toolchains.

## Rules

| Tier | Rule IDs | Evidence |
| --- | --- | --- |
| Bronze | `project-guidance`, `build`, `tests` | Human review of guidance, AI boundaries and review process; configured build and test commands |
| Silver | `formatting`, `static-analysis`, `ai-context`, `architecture-approval`, `architecture-dependencies` | Configured commands plus human approval tied to the exact architecture-spec hash |
| Gold | `maintainability`, `ai-evaluation`, `measurement-plan` | Reviewed maintainability and safety concerns, AI evaluation observations, and coverage/performance approaches |
| Platinum | `requirements`, `clean-code`, `performance`, `traceability`, `coverage` | Reviewed requirements, maintainability, comparable performance evidence and requirements-to-code-to-verification mapping; line and branch coverage against project thresholds |

Use the project's existing tools. For example, a project may use CTest for tests, clang-format for formatting, clang-tidy or cppcheck for analysis, and gcovr to generate Cobertura XML. These tools are examples, not dependencies of this checker. AI evaluation records should distinguish actual runtime observations from structural validation. An unavailable runtime is not a successful evaluation.

## Adoption

Install the opt-in `quality` catalog category alongside the standard core, including `instructions` for the shared policy. With catalog installation, use `--include guides agents instructions skills prompts quality` because `--include` replaces the default selection. Copy `scorecard.example.json` to a project-owned location and replace its placeholders. The example deliberately declares all rules `todo`. Adapt and review the commands and evidence rather than treating the template as project facts.

Run from the consuming repository:

```sh
python .github/skills/quality-scale/tools/check.py quality-scorecard.json --revision "$(git rev-parse HEAD)" --run --mode gate --json-report quality-report.json --markdown-report quality-report.md
```

`--run` explicitly authorizes every configured command in required rules. Without it, commands are reported unavailable. Output files are optional and created exclusively; existing files are not overwritten. The checker requires the supplied full revision to equal `HEAD` and rejects tracked working-tree changes before and after commands. Untracked files are not checked and can affect commands; use an isolated clean checkout and review generated inputs. Reports include command start and finish times, so repeated reports need not be byte-identical.

Exit codes are 0 for a supported tier, or unsupported findings in advisory mode; 1 for an unsupported tier in gate mode; and 2 for invalid inputs, unavailable executables, timeouts, or checker errors. Advisory mode does not turn a finding into a pass.

## Scorecard Format

The scorecard is JSON with `schema_version: 1`, a lowercase `tier`, `owner`, project `scope`, and a `rules` object containing each rule ID exactly once. Every rule has status `todo`, `done`, or `exempt`. Higher-tier rules are not evaluated until the declared tier reaches them.

Command rules use an argument array, repository-relative working directory, and timeout in seconds:

```json
{"status": "done", "command": {"argv": ["ctest", "--test-dir", "build"], "cwd": ".", "timeout_seconds": 300}}
```

Commands run directly without implicit shell interpretation. Paths supplied as command arguments are interpreted by the command, not checked by this tool. Commands are arbitrary code with the user's permissions and may write files or access the network. The checker does **not** sandbox them or verify that they actually implement the intended check. Review configuration and command effects before use; do not run configuration from untrusted changes with secrets or elevated permissions.

Human-review rules point to a repository-relative JSON evidence file:

```json
{"status": "done", "evidence": "quality-evidence/guidance.json"}
```

Each evidence file contains nonempty `reviewer`, `scope`, `revision`, and `reference` strings, plus rule-specific fields:

| Rule | Required fields |
| --- | --- |
| `project-guidance` | `guidance`, `ai_boundaries`, `review_process` |
| `maintainability` | `maintainability`, `safety_concerns` |
| `ai-evaluation` | `scenarios`, `runtime_observations`, `runtime_status` |
| `measurement-plan` | `coverage_approach`, `performance_approach` |
| `requirements` | `requirements`, `requirements_status` |
| `clean-code` | `maintainability` |
| `performance` | `objective`, `baseline`, `measurement`, `environment`, `workload` |
| `traceability` | `requirements`, `implementation`, `verification` |
| `architecture-approval` | `architecture_spec`, `spec_sha256`, `approval_status` |

Fields are descriptions or evidence references; the checker validates their presence, not their meaning or authenticity. Set `requirements_status` to `approved` only after human approval; proposed requirements do not satisfy the rule. Set `runtime_status` to `passed` only for an observed passing evaluation. For `architecture-approval`, `approval_status` must be `approved`, `architecture_spec` must point to the checked-in JSON spec, and `spec_sha256` must match its exact bytes. This approval remains applicable across revisions only while that file is unchanged. Performance measurements must be comparable and reviewed; the checker does not run or interpret benchmarks. Use the `requirements-ears` trace checker when its format applies, or record equivalent reviewed evidence.

The evidence scope must equal the scorecard scope. Evidence for an earlier revision is stale unless it also contains an `applicability` object with nonempty `reviewer`, `source_revision`, `target_revision`, `scope`, and `reason`; the two revisions and scope must match. These are assertions, not authenticated approvals. Evidence for a commit can be supplied as an external CI artifact after that commit is created, avoiding a self-referential commit hash.

The `architecture-dependencies` command should run the checker described in the [architecture-spec reference](../architecture-spec/README.md). It requires a configured CMake File API codemodel reply and `compile_commands.json`; a missing input makes the command fail and cannot pass the quality gate. Review the command configuration before authorizing `--run`.

If the separate `hooks` category and commit traceability policy are adopted,
use `.githooks/README.md` to configure the required CI commit-range gate.
Its commit links can support the `traceability` evidence, but do not replace
the required requirements-to-implementation-to-verification mapping or human
review. The quality-scale checker does not run that gate automatically.

An exemption is only for genuine non-applicability, not unfinished work or unavailable tools. Point to a separate record:

```json
{"status": "exempt", "exemption": "quality-evidence/exemption.json"}
```

The record contains the designated owner, scope, evaluated revision and reason:

```json
{"owner": "project owner", "scope": "project scope", "revision": "full HEAD hash", "reason": "why this rule does not apply"}
```

The checker verifies those fields match the scorecard and revision; it cannot authenticate the owner or determine whether the reason is valid.

## Coverage

For `coverage`, configure a command that regenerates the report, its format and path, the exact included file list, and project-selected percentages:

```json
{
  "status": "done",
  "coverage": {
    "command": {"argv": ["gcovr", "--cobertura", "coverage.xml"], "cwd": ".", "timeout_seconds": 300},
    "report": "coverage.xml",
    "format": "cobertura",
    "files": ["src/example.cpp"],
    "lines_threshold": 90,
    "branches_threshold": 80
  }
}
```

The example thresholds are illustrative, not defaults. Both metrics must have positive valid counts and meet the project's thresholds. The report must be created or refreshed by the command. Cobertura support requires root `lines-covered`, `lines-valid`, `branches-covered`, and `branches-valid` integer attributes and one unique class `filename` per scoped source file. File names must match existing configured POSIX paths exactly. Check your producer's compatibility and document exclusions; the checker trusts the producer's aggregate counts.

The alternative `json` format is:

```json
{
  "schema_version": 1,
  "files": ["src/example.cpp"],
  "counts": {"lines_covered": 9, "lines_valid": 10, "branches_covered": 8, "branches_valid": 10}
}
```

The checker compares exact counts before displaying rounded percentages. Coverage cannot prove test quality or completeness.

## CI And AI

The `quality` category includes `examples/consumer-ci/github-quality.yml.example` and `examples/consumer-ci/gitlab-quality.yml.example` for artifact publication. Restrict command-running jobs to trusted revisions and protect variables and secrets. Neither example runs an AI model or posts a review. A future AI job would need explicit opt-in, a provider-specific privacy and permission review, bounded inputs, cost limits, and clear reporting when skipped. AI findings must remain separate from measured results and human approval.
