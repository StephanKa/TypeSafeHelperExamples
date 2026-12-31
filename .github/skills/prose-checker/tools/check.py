#!/usr/bin/env python3
"""Check Markdown prose without modifying the input."""

import argparse
import json
import math
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


DEFAULT = Path(__file__).resolve().parents[1] / "config"
WORD = re.compile(r"[^\W\d_]+(?:['’-][^\W\d_]+)*|\d+(?:[.,]\d+)*")
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})")
SENTENCE_END = re.compile(r"(?<=[.!?])\s+(?=[A-Z\"'(])")
INLINE_CODE = re.compile(r"(?<!`)(`+)(?!`).*?(?<!`)\1(?!`)")
PROSE_SKIPS = re.compile(
    r"!\[[^\]]*\]\([^)]*\)"
    r"|https?://[^\s<>]+"
    r"|<[^>]+>"
)
LINK = re.compile(r"\[([^\]]+)\]\((?:[^()]|\([^()]*\))*\)|\[([^\]]+)\]\[[^\]]*\]")


def prose_lines(text):
    """Keep Markdown source line numbers while removing common non-prose markup."""
    front = False
    fence = None
    comment = False
    for number, line in enumerate(text.splitlines(), 1):
        if not fence and not front:
            if not comment and not FENCE.match(line):
                line = INLINE_CODE.sub(" ", line)
            parts = []
            while line:
                marker = "-->" if comment else "<!--"
                before, found, after = line.partition(marker)
                if not comment:
                    parts.append(before)
                if not found:
                    break
                comment = not comment
                line = after
            line = " ".join(parts)
        marker = FENCE.match(line)
        if number == 1 and line.strip() == "---":
            front = True
            yield ""
        elif front:
            front = line.strip() not in ("---", "...")
            yield ""
        elif fence:
            if marker and marker[1][0] == fence[0] and len(marker[1]) >= len(fence):
                if not line[marker.end():].strip():
                    fence = None
            yield ""
        elif marker:
            fence = marker[1]
            yield ""
        elif re.match(r"^(?: {4}|\t|\s*\[[^\]]+\]:|\s*[-=]{3,}\s*$)", line):
            yield ""
        else:
            line = re.sub(r"!\[[^\]]*\]\[[^\]]*\]", " ", line)
            line = LINK.sub(lambda m: " " if m.start() and line[m.start() - 1] == "!" else m[1] or m[2], line)
            line = PROSE_SKIPS.sub(" ", line)
            line = re.sub(r"^\s*(?:#{1,6}\s+|[-*+]\s+|\d+[.)]\s+|>+\s*)", "", line)
            yield line


def command(args, text=None):
    result = subprocess.run(args, input=text, capture_output=True, text=True, encoding="utf-8",
                            errors="replace", timeout=60, check=False)
    if result.returncode or result.stderr.strip():
        raise ValueError(result.stderr.strip() or f"exit status {result.returncode}")
    return result.stdout


def vale(config, text):
    output = command(["vale", f"--config={config / 'vale.ini'}", "--no-exit",
                      "--output=JSON", "--ext=.txt"], text)
    return [dict(line=row["Line"], rule=row["Check"], text=row["Match"], message=row["Message"],
                 severity=row["Severity"]) for rows in json.loads(output).values() for row in rows]


def spell(config, language, lines, work):
    words = (config / "dictionary.txt").read_text(encoding="utf-8").splitlines()
    dictionary = work / "personal.dic"
    dictionary.write_text("".join(word.strip() + "\n" for word in words
                                  if word.strip() and not word.lstrip().startswith("#")), encoding="utf-8")
    unknown = set(command(["hunspell", "-i", "UTF-8", "-d", language, "-p", str(dictionary), "-l"],
                          "\n".join(lines) + "\n").splitlines())
    return [dict(line=i, rule=f"spelling.{language}", text=word, message="Check spelling.",
                 severity="warning") for i, line in enumerate(lines, 1)
            for word in sorted(unknown.intersection(WORD.findall(line)))]


def sentences(lines):
    """Treat headings, list items, blank lines, and table rows as prose boundaries."""
    paragraph = ""
    starts = []

    def split():
        start = 0
        for boundary in [*SENTENCE_END.finditer(paragraph), None]:
            end = boundary.start() if boundary else len(paragraph)
            if end > start:
                yield max(line for offset, line in starts if offset <= start), paragraph[start:end]
            if boundary:
                start = boundary.end()

    for number, (raw, text) in enumerate(lines, 1):
        separate = re.match(r"\s*(?:[#>|]|[-*+]\s|\d+[.)]\s)", raw)
        if not text.strip() or separate:
            yield from split()
            paragraph, starts = "", []
        if text.strip():
            starts.append((len(paragraph) + bool(paragraph), number))
            paragraph = (paragraph + " " + text.strip()).strip()
        if separate:
            yield from split()
            paragraph, starts = "", []
    yield from split()


def phrase_regex(phrases):
    if not isinstance(phrases, list) or not all(isinstance(p, str) and p.strip() for p in phrases):
        raise ValueError("phrase lists must contain non-empty strings")
    if phrases:
        return re.compile(r"(?<!\w)(?:" + "|".join(re.escape(p) for p in sorted(phrases, key=len, reverse=True))
                          + r")(?!\w)", re.IGNORECASE)


def density(config, rows, summary):
    settings = json.loads((config / "density.json").read_text(encoding="utf-8"))
    limit = settings["long_sentence_words"]
    if type(limit) is not int or limit < 1:
        raise ValueError("long_sentence_words must be a positive integer")
    vague = phrase_regex(settings["vague_phrases"])
    technical = phrase_regex(settings["technical_terms"])
    words = [len(WORD.findall(text)) for _, text in rows]
    total = sum(words)
    technical_hits = sum(len(technical.findall(text)) for _, text in rows) if technical else None
    vague_hits = sum(len(vague.findall(text)) for _, text in rows) if vague else 0
    summary.update(words=total, sentences=len(words),
                   words_per_sentence=round(total / len(words), 2) if words else None,
                   technical_terms_per_100_words=round(100 * technical_hits / total, 2)
                   if total and technical_hits is not None else None,
                   vague_phrases_per_100_words=round(100 * vague_hits / total, 2) if total else None)
    for (line, text), count in zip(rows, words):
        if count > limit:
            yield dict(line=line, rule="density.sentence-length", text=text,
                       message=f"{count} words; review above {limit}.", severity="suggestion")
        if vague:
            for phrase in sorted(set(vague.findall(text))):
                yield dict(line=line, rule="density.vague-phrase", text=phrase,
                           message="Check if this passage needs more concrete wording.", severity="suggestion")


def perplexity(model_dir, rows):
    if not model_dir.is_dir():
        raise ValueError("--lm-model must name a local model directory")
    os.environ["HF_HUB_OFFLINE"] = "1"
    import torch
    from transformers import AutoModelForCausalLM, AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(model_dir, local_files_only=True)
    model = AutoModelForCausalLM.from_pretrained(model_dir, local_files_only=True).eval()
    with torch.inference_mode():
        for line, text in rows:
            tokens = tokenizer(text, return_tensors="pt", truncation=True, max_length=128).input_ids
            if tokens.shape[1] >= 2:
                loss = model(tokens, labels=tokens).loss.item()
                if math.isfinite(loss) and loss < 700:
                    yield dict(line=line, text=text, perplexity=round(math.exp(loss), 1))


def parse_range(value):
    match = re.fullmatch(r"([1-9]\d*):([1-9]\d*)", value)
    if match and int(match[1]) <= int(match[2]):
        return int(match[1]), int(match[2])
    raise argparse.ArgumentTypeError("expected inclusive START:END")


def main():
    # Windows consoles and pipes default to a legacy code page; Markdown and JSON use UTF-8.
    for stream in (sys.stdin, sys.stdout):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", help="Markdown path or - for stdin")
    parser.add_argument("--lines", type=parse_range)
    parser.add_argument("--config", type=Path, default=DEFAULT)
    parser.add_argument("--language", default="en_US", help="installed Hunspell dictionary")
    parser.add_argument("--lm-model", type=Path, help="optional local Transformers causal model directory")
    args = parser.parse_args()
    report = dict(source=args.source, tools={}, findings=[], density={})
    try:
        text = sys.stdin.read() if args.source == "-" else Path(args.source).read_text(encoding="utf-8")
        raw = text.splitlines()
        low, high = args.lines or (1, len(raw))
        if args.lines and high > len(raw):
            raise ValueError("line range extends past the input")
    except (OSError, ValueError) as error:
        report["tools"]["input"] = {"status": "failed", "message": str(error)}
        print(json.dumps(report, indent=2))
        return 2
    config = args.config.resolve()
    lines = list(prose_lines(text))
    rows = [(line, sentence) for line, sentence in sentences(zip(raw, lines)) if low <= line <= high]

    def run(name, check, *, measurements=False):
        try:
            findings = list(check())
            if measurements:
                report[name] = findings
            else:
                report["findings"].extend(dict(row, tool=name) for row in findings if low <= row["line"] <= high)
            report["tools"][name] = {"status": "ok"}
        except (OSError, ValueError, KeyError, TypeError, ImportError, RuntimeError, subprocess.SubprocessError) as error:
            report["tools"][name] = {"status": "failed", "message": str(error)}

    with tempfile.TemporaryDirectory(prefix="prose-check-") as directory:
        run("vale", lambda: vale(config, "\n".join(lines) + "\n"))
        run("hunspell", lambda: spell(config, args.language, lines, Path(directory)))
        run("density", lambda: density(config, rows, report["density"]))
        if args.lm_model:
            run("perplexity", lambda: perplexity(args.lm_model.resolve(), rows), measurements=True)
    report["findings"].sort(key=lambda row: (row["line"], row["tool"], row["rule"], row["text"]))
    print(json.dumps(report, indent=2, ensure_ascii=False))
    if any(tool["status"] != "ok" for tool in report["tools"].values()):
        return 2
    return int(any(row["severity"] in ("error", "warning") for row in report["findings"]))


if __name__ == "__main__":
    sys.exit(main())
