---
description: "Preview or apply an authorized update of bootstrap-managed files in a consumer repository."
---

# Update the C++ AI Assistants Bootstrap

Follow the [bootstrap-update skill](../skills/bootstrap-update/SKILL.md).
This prompt is a thin entry point for the VS Code Local harness; use the skill
directly in other harnesses.

Start with a read-only preview using the consumer manifest, pinned bootstrap
checkout, target tag, migration guides, and sync status. Preserve customizations,
sidecars, removed paths, and local worktree changes. Never delete files or
initialize an absent manifest.

Present the file-by-file plan, conflicts, and all resulting update effects.
Wait for explicit approval before running the update without `--dry-run`.
