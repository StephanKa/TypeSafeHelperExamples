---
name: prose-checker
description: "Check Markdown documents or exact Markdown drafts with Vale, Hunspell, and advisory density metrics. Use before presenting proposed documentation wording or to add tool evidence to a Markdown review."
---

# Check Prose

Follow [the shared AI policy](../../instructions/core-policy.instructions.md) for authorization and reporting.

## Use And Boundaries

- Use to check Markdown files or an exact Markdown draft for spelling, project wording rules, and sentence density.
- The CLI is opt-in. The optional MCP server also provides this check from its pinned checkout. Both require Python 3.11+, Vale 3.x, and Hunspell with a dictionary on `PATH`; see [the README](README.md).
- The checker is read-only. It does not edit documents, install tools, add hooks, or configure CI.
- Use it only for Markdown, including requirements documents. Requirements Engineer owns requirement changes; do not alter approved wording without authorization. C++ comments, Doxygen, docstrings, and commit messages belong to their respective review workflows.
- Density metrics are advisory. Do not add detail or jargon, or remove necessary technical content, to change a metric.

## Procedure

1. Read the applicable writing rules and review the project's checker configuration before use.
2. When the connected MCP server meets the shared trust limits, call `check_prose` with either a consumer-relative `source` or exact `draft`. Optionally pass `lines`, a consumer-relative `config`, and `language`. Otherwise run `python .github/skills/prose-checker/tools/check.py FILE.md`, using `-` for a draft and `--lines START:END` for a range. Pass the project's configuration with `--config PATH` when appropriate.
3. For Markdown adaptations, also run the context inventory as required by the shared policy. The MCP prose tool does not replace that check.
4. Read the JSON `tools` status first. A failed or missing tool is not a pass; report it as unavailable with its message. Report MCP errors rather than silently switching methods.
5. For a draft, use findings as revision feedback without changing technical meaning, then recheck the revision. Report unresolved findings rather than suppressing them.
6. For an existing source file, report findings only. Apply changes only when the user or the calling workflow has authorized editing that file.

## Output

Return:

- The checked source (file path, line range, or "draft") and the MCP call or command used.
- The status of each tool, separating failed or unavailable checks from findings.
- Material findings with line, rule, matched text, and suggested correction.
- Density metrics, labeled advisory, with any flags reviewed in context.
- Remaining findings after the final pass and why they were kept.
