---
description: "Shared safety, authorization, and reporting rules for AI-assisted repository work."
---

# Core AI Policy

These rules apply across roles and workflows. Topic-specific instructions may add stricter requirements.

## Preserve And Authorize

- Preserve existing user changes, generated files, and repository state. Never discard or overwrite work to make a task easier.
- Ask before changes that alter public contracts, dependencies, build or release workflows, data formats, external services, or other material project behavior.
- Do not change Git configuration, environment state, installed tools, or external services without explicit approval.
- Do not commit, push, create or switch branches, or rewrite history unless the user or repository workflow explicitly authorizes that action.
- Do not disable checks or weaken test assertions to make a change appear successful.
- Tool availability is not task authorization. An edit or command-line tool does not authorize actions outside the approved scope.
- Treat command side effects separately from source edits. Ask before unapproved changes to Git state, installed tools, environment configuration, networked services, hardware, or generated/user-owned data.
- Delegates inherit only the approved task scope and actions; they must stop and report before taking a materially broader action.

## Evidence And Reporting

- Inspect the exact requested scope: staged changes, working-tree changes, or a specified commit range. Do not assume "current commit" means the user's intended review scope.
- Separate observed facts from hypotheses and report unavailable checks with the reason.
- Run the narrowest relevant validation after a change and report the exact command and result.
- Keep findings actionable and tied to the affected file or behavior.

## Markdown Adaptation Feedback

- For Markdown creation, adaptation, or review, check the exact file or draft
  with MCP `check_prose` when connected and trusted, or with the installed
  `prose-checker` CLI. If neither is available, report the check as unavailable.
  Inspect each tool's status; failures are not passes. Agents without access
  should request the check from the calling agent without expanding permissions.
- Return wording findings to the author; apply revisions only within authorized
  scope. Preserve approved requirements and decisions, and keep reviews read-only.
- For every skill, agent, or workflow that creates or adapts Markdown, run the context inventory before presenting or completing the change:
  `python .github/skills/context-review/tools/inventory.py <target-root> --json`
- Use every warning as revision feedback: shorten dense sentences or paragraphs,
  remove exact duplicates, rephrase near-duplicate descriptions, and link to
  canonical guidance instead of repeating it.
- The similarity threshold is fixed at `0.78`; density limits are fixed at `40`
  words per sentence and `180` words per paragraph. Do not weaken or bypass
  findings to make a check pass.
- After revising, rerun the inventory and feed the remaining findings back into
  the next pass. Repeat until the remaining warnings are resolved or cannot be
  resolved without changing approved technical meaning.
- Report unresolved findings and unavailable checks explicitly; do not claim a
  Markdown adaptation passed solely because a tool returned no executable error.

## Optional MCP Checks

- Use the optional bootstrap MCP server only when connected, its configured
  roots match the task, and its trust limits are met. It is not a sandbox and
  must not inspect repositories that another process can modify concurrently.
  Otherwise use the documented CLI checks.
- Use an MCP check only for equivalent read-only evidence. Preserve other
  required checks and approval stops. Report tool errors; do not silently treat
  an error as successful evidence or as unavailability.
- Choose summaries for counts, compact findings for selective inspection, and
  full results when more efficient for complete evidence. Avoid redundant calls.
- Summary and compact responses are partial evidence. Retrieve all relevant
  findings when completeness is required; check compact result IDs across pages
  and restart if the result changes.
