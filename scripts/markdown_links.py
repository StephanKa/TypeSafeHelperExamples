#!/usr/bin/env python3
"""Shared, read-only Markdown link checks for repository and consumer audits."""

from __future__ import annotations

import posixpath
import re
from urllib.parse import unquote, urlsplit


LINK_PATTERN = re.compile(r"!?(\[[^\]]*\])\((<[^>]+>|[^)\s]+)(?:\s+[^)]*)?\)")
REFERENCE_PATTERN = re.compile(r"!?\[([^\]]+)\]\[([^\]]*)\]")
DEFINITION_PATTERN = re.compile(r"^\s{0,3}\[([^\]]+)\]:\s*(<[^>]+>|\S+)", re.IGNORECASE)
INLINE_CODE_PATTERN = re.compile(r"`+[^`]*`+")
HEADING_PATTERN = re.compile(r"^\s{0,3}(#{1,6})\s+(.+?)\s*#*\s*$")
HTML_ANCHOR_PATTERN = re.compile(r"""<a\b[^>]*(?:id|name)\s*=\s*['"]([^'"]+)['"]""", re.IGNORECASE)
HTML_TAG_PATTERN = re.compile(r"<[^>]*>")
HEADING_PUNCTUATION_PATTERN = re.compile(r"[^\w\- ]", re.UNICODE)


def _unfenced_lines(text: str) -> list[str]:
    lines: list[str] = []
    fence_character = ""
    fence_length = 0

    for line in text.splitlines():
        fence_match = re.match(r"^\s*(`{3,}|~{3,})", line)
        if fence_match:
            marker = fence_match.group(1)
            if not fence_character:
                fence_character = marker[0]
                fence_length = len(marker)
            elif marker[0] == fence_character and len(marker) >= fence_length:
                fence_character = ""
                fence_length = 0
            lines.append("")
        elif fence_character:
            lines.append("")
        else:
            lines.append(line)
    return lines


def markdown_without_code(text: str) -> list[str]:
    return [INLINE_CODE_PATTERN.sub("", line) for line in _unfenced_lines(text)]


def _normalize_reference(label: str) -> str:
    return " ".join(label.split()).casefold()


def _heading_slug(heading: str) -> str:
    heading = HTML_TAG_PATTERN.sub("", heading)
    heading = re.sub(r"\[([^\]]+)\]\([^)]*\)", r"\1", heading)
    heading = heading.replace("`", "")
    heading = HEADING_PUNCTUATION_PATTERN.sub("", heading.lower())
    return re.sub(r"\s+", "-", heading.strip())


def _anchors(text: str) -> set[str]:
    anchors: set[str] = set()
    slug_counts: dict[str, int] = {}
    for line in _unfenced_lines(text):
        anchors.update(HTML_ANCHOR_PATTERN.findall(INLINE_CODE_PATTERN.sub("", line)))
        heading = HEADING_PATTERN.match(line)
        if heading:
            slug = _heading_slug(heading.group(2))
            count = slug_counts.get(slug, 0)
            anchors.add(slug if count == 0 else f"{slug}-{count}")
            slug_counts[slug] = count + 1
    return anchors


def check_markdown_links(
    relative_path: str,
    text: str,
    files: set[str],
    markdown: dict[str, str],
    *,
    path_aliases: dict[str, str] | None = None,
) -> list[tuple[int, str]]:
    """Return (line, finding) pairs for broken local paths, fragments, and references."""
    visible_lines = markdown_without_code(text)
    reference_definitions: dict[str, tuple[str, int]] = {}
    for line_number, line in enumerate(visible_lines, start=1):
        definition = DEFINITION_PATTERN.match(line)
        if definition:
            key = _normalize_reference(definition.group(1))
            target = definition.group(2).strip("<>")
            reference_definitions[key] = (target, line_number)

    links: list[tuple[int, str]] = []
    for line_number, line in enumerate(visible_lines, start=1):
        if DEFINITION_PATTERN.match(line):
            continue
        covered_spans: list[tuple[int, int]] = []
        for match in LINK_PATTERN.finditer(line):
            target = match.group(2).strip("<>")
            links.append((line_number, target))
            covered_spans.append(match.span())

        for match in REFERENCE_PATTERN.finditer(line):
            if any(start <= match.start() < end for start, end in covered_spans):
                continue
            label = match.group(2) or match.group(1)
            definition = reference_definitions.get(_normalize_reference(label))
            if definition is None:
                links.append((line_number, f"__undefined_reference__:{label}"))
            else:
                links.append((line_number, definition[0]))

    errors: list[tuple[int, str]] = []
    for line_number, target in links:
        if target.startswith("__undefined_reference__:"):
            label = target.split(":", 1)[1]
            errors.append((line_number, f"undefined Markdown reference: {label}"))
            continue

        parsed = urlsplit(target)
        if parsed.scheme or parsed.netloc:
            continue

        candidate = relative_path
        if parsed.path:
            decoded_path = unquote(parsed.path)
            candidate = (
                posixpath.normpath(decoded_path.lstrip("/"))
                if decoded_path.startswith("/")
                else posixpath.normpath(posixpath.join(posixpath.dirname(relative_path), decoded_path))
            )
            path_exists = (
                candidate in files
                or (path_aliases is not None and path_aliases.get(candidate) in files)
                or any(path.startswith(candidate.rstrip("/") + "/") for path in files)
            )
            if not path_exists:
                errors.append((line_number, f"broken local link: {target}"))
                continue

        fragment = unquote(parsed.fragment)
        if fragment and candidate.lower().endswith(".md"):
            target_markdown = markdown.get((path_aliases or {}).get(candidate, candidate))
            if target_markdown is not None and fragment not in _anchors(target_markdown):
                errors.append((line_number, f"broken local fragment: {target}"))
    return errors
