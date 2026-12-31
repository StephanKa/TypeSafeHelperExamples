# Prose checker

The checker runs Vale, Hunspell, and advisory density checks on Markdown or an exact draft. It does not edit documents or install hooks. The optional MCP server exposes the same checks from a pinned bootstrap checkout; see that checkout's MCP guide.

## Setup

- The prose checker is opt-in. Install it with the `prose` catalog category, for example `python scripts/sync_bootstrap.py install <consumer> --tag <tag> --upstream-repo . --include guides agents instructions skills prompts prose`. For manual adoption, copy `.github/agents/prose-checker.agent.md`, `.ai/agents/prose-checker.md`, and this whole `.github/skills/prose-checker/` directory together.
- To add it to an existing catalog-managed consumer, append `prose` to `selection.categories` in `bootstrap-manifest.json`, then review `sync_bootstrap.py status` and run `update`.
- Install Python 3.11 or newer, Vale 3.x, Hunspell, and a Hunspell dictionary such as `en_US`. Put both tools on `PATH`.
- Adapt the bundled `config/` directory, or copy it to a project location and pass `--config PATH`. Locally edited configuration files are reported as local changes during updates and are not overwritten.

## Run

```bash
python .github/skills/prose-checker/tools/check.py docs/design.md
python .github/skills/prose-checker/tools/check.py docs/design.md --lines 10:25
printf '%s\n' 'The service validates the request.' |
  python .github/skills/prose-checker/tools/check.py -
```

Use `python3` instead of `python` where that is the interpreter name.

The command returns JSON with tool status, findings, and density metrics. Exit code `0` means no warnings or errors, `1` means warnings or errors were found, and `2` means input or a check failed. Suggestions alone do not change the exit code. Line numbers refer to the Markdown source; sentence findings use the first line of the sentence.

## Configure

- `config/vale.ini` and `config/styles/`: project wording rules. Rules run on extracted plain text, so use a `[*.txt]` section.
- `config/dictionary.txt`: one approved spelling per line. Select the installed base dictionary with `--language`.
- `config/density.json`: sentence length for review, vague phrases, and technical terms. The checker reports phrase rates and sentence length without a calibrated score or baseline.
- `--lm-model PATH`: optional perplexity from a local Hugging Face causal model directory. Install `torch` and `transformers` in the same Python environment. The check runs offline, truncates each sentence to 128 model tokens, and does not apply percentile thresholds.

Extraction skips common Markdown code blocks, inline code, HTML comments, and link destinations. It keeps link labels and preserves source line numbers. It is not a full Markdown parser; validate project-specific syntax before relying on its findings.

## Review drafts

Follow the [prose-checker workflow](SKILL.md) for draft correction passes and reporting.
