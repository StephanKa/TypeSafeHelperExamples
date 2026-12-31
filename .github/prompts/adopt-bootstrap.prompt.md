---
description: "Plan an initial adoption of the C++ AI Assistants Bootstrap in a consumer repository."
---

# Adopt the C++ AI Assistants Bootstrap

Follow the [bootstrap-adopt skill](../skills/bootstrap-adopt/SKILL.md).
This prompt is a thin entry point for the VS Code Local harness; use the skill
directly in other harnesses.

Plan the initial adoption only. Inspect the bootstrap repository and the open
consumer repository read-only, establish the consumer's real build and
documentation workflows, and ask about unresolved project facts.

Ask whether the bootstrap repository itself should be added to the consumer.
Do not infer this decision. The answer determines whether to consider a
submodule, pinned source archive or release artifact, one-time/manual copy, or
catalog-managed integration. Do not infer a source arrangement or copy
`bootstrap-manifest.json` from the existing checkout.

Present a file-by-file adoption plan and wait for explicit approval before
changing consumer files. Do not run hardware operations or verify commands
while gathering MCP command inventory data.
