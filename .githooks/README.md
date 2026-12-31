# Optional Commit Traceability

The [commit checker](check_commit_message.py) uses Conventional Commits.
Strict requirement traceability is opt-in. Without a policy, existing message
linting and the [hook](commit-msg) retain their behavior.

## Adopt The Policy

Copy [traceability.example.json](traceability.example.json) to
`.githooks/traceability.json` and set `requirements` to the canonical
repository-relative Markdown files. Paths use `/` in JSON, including on Windows.
The example is inactive until copied. It does not create or approve requirements.

The policy has exactly four fields:

- `schema_version`: `1`.
- `requirements`: a nonempty list of canonical requirement files.
- `change_requests`: canonical maintenance change-record files, or `[]`.
- `exception_categories`: allowed exception names, or `[]`.

The checker indexes records in the EARS requirements format: a heading such as
`### SUB-STORAGE-001 - Store completed logs` and a field such as
`- Status: Approved`. IDs must be unique across the configured files. Fenced
examples and HTML comments are not records. Custom ID prefixes are supported;
IDs use uppercase letters, digits, underscores, and hyphen-separated segments.
Other formats need an explicit adapter before adopting this policy.

Keep the existing requirement hierarchy and verification matrix authoritative.
This checker indexes identity and status; run the requirements-ears trace
checker separately when available to validate hierarchy and document structure.

## Write Traceable Messages

```text
fix(storage): preserve completed logs after restart

Flush pending metadata before reporting successful persistence.

Requirement: SUB-STORAGE-001
Requirement: SYS-LOG-001
```

Use one `Requirement: <ID>` trailer per ID in the final Git trailer block,
separated from the body by a blank line. The key is case-insensitive; IDs are
case-sensitive. Comma-separated lists, duplicate IDs, unknown IDs, and IDs found
only in body prose do not satisfy the gate. Other trailers, including
`BREAKING CHANGE` and `Co-authored-by`, remain supported.

Prefer the most specific applicable requirement. Parent references are
optional: follow the canonical hierarchy rather than copying the full ancestry
into every message. Multiple references are appropriate for cross-cutting work.
A link asserts relevance, not complete implementation or successful verification.

Implementation, tests, and mixed changes require referenced requirements to
have status `Approved`. A commit changing only configured requirement files may
reference `Proposed`, `Approved`, or `Deprecated` records. Keep deprecated
records instead of deleting history. Adding an index, implementation, or test
file makes a commit mixed; split drafting from that work when necessary.

No commit type bypasses traceability. Git-generated merge, revert, fixup, and
squash messages also need trailers when strict mode is enabled. The existing
header exemptions for those generated subjects remain unchanged.

## Handle Maintenance Without Fake Requirements

To permit maintenance exceptions, configure both `change_requests` and
`exception_categories`, for example `["docs/change-requests.md"]` and
`["maintenance"]`. Both lists are empty by default, disabling exceptions.

An authorized reviewer records a change request in that canonical file:

```markdown
### ENG-247 - Update the runner image

- Status: Approved
- Category: maintenance
```

The corresponding message uses exactly one category and one change-request ID:

```text
ci: update build runner image

Traceability-Exception: maintenance
Change-Request: ENG-247
```

The ID must resolve uniquely to an `Approved` record with the same category.
Requirement and exception trailers cannot be combined. An issue URL or a
nonempty explanation alone is not an approved exception. Records can link to an
external tracker, but the checker makes no network requests and does not
authenticate approval or verify external links.

## Run The Gates

The local hook auto-detects `.githooks/traceability.json`. Install it only with
authorization; copying the files does not enable Git hooks. With a policy
present, this command checks a proposed message against the **staged index**:

```sh
python .githooks/check_commit_message.py message.txt --policy .githooks/traceability.json
```

Unstaged requirement edits cannot make a staged implementation pass.
The policy itself is read from the supplied working-tree file.

For CI, supply the policy explicitly so deleting it fails instead of disabling
strict mode:

```sh
python .githooks/check_commit_message.py --policy .githooks/traceability.json --base BASE_SHA --head HEAD_SHA
```

The checker resolves both revisions and checks every commit reachable from
`HEAD_SHA` but not their merge base, including merge commits. It reads messages
and registry records from each commit, not the current checkout. Requirement
status changes in later commits do not retroactively fix earlier commits.
Changed paths are measured against the first parent, or the empty tree for a
root commit. Missing history, missing registries, malformed policy, and empty
ranges fail explicitly; fetch sufficient history and select a real baseline.

Exit codes are `0` for success, `1` for message findings, and `2` for invalid
inputs or unavailable Git/history/files. Findings identify the failing commit
in range mode. The checker does not modify Git state or call an AI service.

Use the [GitHub](../examples/consumer-ci/github-traceability.yml.example) or
[GitLab](../examples/consumer-ci/gitlab-traceability.yml.example) example and
make the job a required merge check. Adapt the default branch and baseline.
Do not lint pre-adoption history. A first push without a valid previous SHA
needs an explicitly chosen baseline, not a silent skip.

Protect the validator, policy, requirement approvals, exception records, and
CI configuration with review and branch protections. A contributor-editable
script cannot make itself a tamper-proof gate. For stronger enforcement, run a
trusted validator and policy from a protected revision or organization pipeline.
Do not execute changed checker code with secrets or elevated permissions.

Check every commit that will remain in history. Squash and merge automation
must preserve trailers and validate the **actual final message** before
creating the commit; checking the PR title is insufficient. The examples also
check default-branch pushes, detecting final-message problems after merging.
That post-merge check is not a substitute for a pre-merge final-message gate.

Commit links supplement requirements-to-code-to-verification evidence. They do
not prove semantic relevance, user approval, or requirement satisfaction.
