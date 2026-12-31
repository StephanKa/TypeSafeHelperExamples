---
name: bootstrap-adopt
description: 'Use when the user explicitly asks to plan or apply an initial adoption of this C++ AI-assistant bootstrap in a consumer repository; planning is read-only and edits require approval of the plan.'
---

# Bootstrap Adoption For A Consumer

Follow [the shared AI policy](../../instructions/core-policy.instructions.md).

## Use And Boundaries

- Use for an explicitly requested initial adoption of the bootstrap in a consumer repository. For a consumer that already has `bootstrap-manifest.json`, use [bootstrap-update](../bootstrap-update/SKILL.md) instead.

- Planning is read-only. Do not edit consumer files until the user approves a file-by-file plan; approval covers only the listed changes.

- Do not assume that the consumer uses the example profile, CMake, Conan, a particular test framework, or a particular branch policy. Select no profile unless its assumptions match the consumer.

- Never stage, commit, switch branches, replace consumer `.github/`, `.ai/`, `AGENTS.md`, `BUILD.md`, or `docs/` wholesale, or discard changes unless explicitly requested.

## Procedure

1. Inspect the consumer repository read-only. Identify project type, language standards, build and package tools, configure, build, test, documentation and other project commands, assistant customization files, documentation layout, and any local changes. Check existing build guidance, presets and scripts; treat commands found there as candidates, not automatically verified facts.

2. Ask whether the bootstrap repository itself should be added to the consumer repository. Do not infer the answer from an existing local checkout or submodule. If yes, ask or establish the intended source arrangement before planning:
   - submodule;
   - pinned source archive or release artifact;
   - one-time/manual copy with no retained upstream checkout; or
   - catalog-managed integration with `sync_bootstrap.py`.

   If no, keep the bootstrap external and plan only copies or adaptations into live consumer files. Do not add a submodule, download an archive, change Git configuration, or create a catalog manifest unless the corresponding decision is authorized. If the repository must be added for a catalog-managed workflow, preserve the selected tag and stop for approval of Git/state-changing actions in the plan.

3. Ask focused questions only for facts that cannot be established from repository files, especially undocumented or ambiguous commands, intended profile choice, and which local instructions are canonical. Ask whether the optional MCP command inventory is wanted and which commands to expose, including any project-specific hardware operations. Do not invent missing commands.

4. From the bootstrap checkout, review `README.md`, `AGENTS.md.example`, `BUILD.md.example`, `profiles/README.md`, and the selected profile.

5. Use MCP `audit_consumer` or run `python scripts/audit_consumer.py <consumer-root> --json` from the bootstrap checkout when available. Treat its output as advisory findings and verify each against the consumer repository.

6. Produce a file-by-file adoption plan. For each item, state whether it is required, optional, or not applicable, whether the upstream repository or source artifact is retained, and how local customization will be preserved. If MCP command discovery is wanted, include the proposed consumer-owned `.cpp-ai-commands.json`, command sources, declared verification evidence, client configuration and external pinned server setup. Read `doc/mcp-server.md` in that checkout for the format and trust limits; stop if the required server or guide is unavailable. Explain that discovery does not run or verify commands, and preserve existing client configuration. When the consumer wants catalog-managed updates, propose `scripts/sync_bootstrap.py install` with the exact categories and profile; it writes `bootstrap-manifest.json` and never overwrites existing files.

7. Show the plan and stop for explicit approval.

8. After approval, apply only the agreed changes. Keep one project-wide guide, preserve required metadata in agent, instruction, prompt, and skill files, and keep `docs/` structure proportional to its content. Never copy example facts into live instructions without replacing them with verified project facts. If a local rule conflicts with the bootstrap, preserve the local rule and ask before changing it.

9. Run the consumer's authorized documented checks and the consumer audit. Do not execute discovered commands merely to populate or verify the inventory; hardware operations require separate explicit authorization. Report failures or unavailable checks without hiding them.

## Output

Report the consumer facts established, questions asked and answers, the file-by-file plan and approval state, changed and skipped files, selected profile or why none was selected, exact commands and results, and unresolved decisions. Do not broaden agent authority or weaken the consumer's existing authorization rules without explicit approval.
