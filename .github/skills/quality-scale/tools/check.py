#!/usr/bin/env python3
"""Evaluate an opted-in project's quality scale without installing tools."""

from __future__ import annotations

import argparse
import hashlib
import json
import math
import subprocess
import sys
import xml.etree.ElementTree as ET
from datetime import datetime, timezone
from pathlib import Path, PurePosixPath


TIERS = ("bronze", "silver", "gold", "platinum")
RULES = {
    "project-guidance": ("bronze", "review"),
    "build": ("bronze", "command"),
    "tests": ("bronze", "command"),
    "formatting": ("silver", "command"),
    "static-analysis": ("silver", "command"),
    "ai-context": ("silver", "command"),
    "architecture-approval": ("silver", "review"),
    "architecture-dependencies": ("silver", "command"),
    "maintainability": ("gold", "review"),
    "ai-evaluation": ("gold", "review"),
    "measurement-plan": ("gold", "review"),
    "requirements": ("platinum", "review"),
    "clean-code": ("platinum", "review"),
    "performance": ("platinum", "review"),
    "traceability": ("platinum", "review"),
    "coverage": ("platinum", "coverage"),
}
REVIEW_FIELDS = {
    "project-guidance": ("guidance", "ai_boundaries", "review_process"),
    "architecture-approval": ("architecture_spec", "spec_sha256", "approval_status"),
    "maintainability": ("maintainability", "safety_concerns"),
    "ai-evaluation": ("scenarios", "runtime_observations", "runtime_status"),
    "measurement-plan": ("coverage_approach", "performance_approach"),
    "requirements": ("requirements", "requirements_status"),
    "clean-code": ("maintainability",),
    "performance": ("objective", "baseline", "measurement", "environment", "workload"),
    "traceability": ("requirements", "implementation", "verification"),
}


class QualityError(ValueError):
    """Invalid quality scale input or an operational error."""


def text(value: object, label: str) -> str:
    if not isinstance(value, str) or not value.strip():
        raise QualityError(f"{label} must be a non-empty string")
    return value


def object_value(value: object, label: str) -> dict:
    if not isinstance(value, dict):
        raise QualityError(f"{label} must be an object")
    return value


def load_json(path: Path) -> dict:
    def unique(pairs: list[tuple[str, object]]) -> dict:
        result = {}
        for key, value in pairs:
            if key in result:
                raise QualityError(f"duplicate JSON key: {key}")
            result[key] = value
        return result

    try:
        data = json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique)
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise QualityError(f"cannot read {path}: {error}") from error
    return object_value(data, str(path))


def safe_path(root: Path, value: object, label: str, *, allow_root: bool = False) -> Path:
    name = text(value, label)
    if "\\" in name:
        raise QualityError(f"{label} must use repository-relative POSIX paths")
    parts = PurePosixPath(name)
    if (
        parts.is_absolute()
        or ".." in parts.parts
        or ":" in name
        or (name == "." and not allow_root)
        or (name != "." and parts.as_posix() != name)
    ):
        raise QualityError(f"{label} must remain inside the repository")
    path = (root / Path(*parts.parts)).resolve()
    if not path.is_relative_to(root):
        raise QualityError(f"{label} escapes the repository")
    return path


def git(root: Path, *args: str) -> str:
    try:
        result = subprocess.run(
            ["git", "-C", str(root), *args], capture_output=True, text=True, check=False
        )
    except OSError as error:
        raise QualityError(f"cannot execute git: {error}") from error
    if result.returncode:
        raise QualityError(f"git {' '.join(args)} failed: {result.stderr.strip()}")
    return result.stdout.strip()


def valid_review(root: Path, record: dict, rule: str, revision: str, scope: str) -> str:
    for field in ("reviewer", "scope", "revision", "reference", *REVIEW_FIELDS[rule]):
        text(record.get(field), f"{rule} review.{field}")
    if record["scope"] != scope:
        return "unverified: review scope does not match"
    if rule == "requirements" and record["requirements_status"] != "approved":
        return "unverified: requirements are not recorded as approved"
    if rule == "ai-evaluation" and record["runtime_status"] != "passed":
        return "unverified: AI runtime evaluation was not recorded as passed"
    if rule == "architecture-approval":
        if record["approval_status"] != "approved":
            return "unverified: architecture spec is not recorded as approved"
        spec_path = safe_path(root, record["architecture_spec"], "architecture spec")
        if not spec_path.is_file():
            return "unverified: architecture spec is unavailable"
        digest = hashlib.sha256(spec_path.read_bytes()).hexdigest()
        if record["spec_sha256"] != digest:
            return "unverified: architecture spec hash does not match approval"
        return "human-reviewed"
    if record["revision"] != revision:
        if "applicability" not in record:
            return "stale: no reviewed applicability record"
        applicability = object_value(record.get("applicability"), f"{rule} applicability")
        for field in ("reviewer", "source_revision", "target_revision", "scope", "reason"):
            text(applicability.get(field), f"{rule} applicability.{field}")
        if (applicability["source_revision"], applicability["target_revision"], applicability["scope"]) != (
            record["revision"], revision, scope
        ):
            return "stale: applicability record does not match"
    return "human-reviewed"


def validate_command(root: Path, config: dict) -> Path:
    argv = config.get("argv")
    if not isinstance(argv, list) or not argv or not all(isinstance(x, str) and x for x in argv):
        raise QualityError("command argv must be a non-empty array of non-empty strings")
    cwd = safe_path(root, config.get("cwd"), "command cwd", allow_root=True)
    if not cwd.is_dir():
        raise QualityError(f"command directory does not exist: {cwd}")
    timeout = config.get("timeout_seconds")
    if type(timeout) is not int or not 1 <= timeout <= 3600:
        raise QualityError("command timeout_seconds must be an integer from 1 to 3600")
    return cwd


def run_command(root: Path, config: dict, revision: str, enabled: bool) -> dict:
    cwd = validate_command(root, config)
    argv = config["argv"]
    timeout = config["timeout_seconds"]
    result = {"argv": argv, "cwd": config["cwd"], "revision": revision, "timeout_seconds": timeout}
    if not enabled:
        result["status"] = "unavailable: command execution not authorized"
        return result
    result["started"] = datetime.now(timezone.utc).isoformat()
    try:
        completed = subprocess.run(argv, cwd=cwd, timeout=timeout, check=False)
        result["returncode"] = completed.returncode
        result["status"] = "machine-passed" if completed.returncode == 0 else "failed"
    except subprocess.TimeoutExpired:
        result["status"] = "unavailable: command timed out"
        result["execution_error"] = True
    except OSError as error:
        result["status"] = f"unavailable: {error}"
        result["execution_error"] = True
    result["finished"] = datetime.now(timezone.utc).isoformat()
    return result


def coverage_counts(root: Path, config: dict) -> dict:
    path = safe_path(root, config.get("report"), "coverage report")
    scope = config.get("files")
    if (
        not isinstance(scope, list)
        or not scope
        or not all(isinstance(item, str) and item for item in scope)
        or len(set(scope)) != len(scope)
    ):
        raise QualityError("coverage files must be a non-empty array of unique paths")
    for item in scope:
        safe_path(root, item, "coverage file")
    try:
        if config.get("format") == "json":
            report = load_json(path)
            if report.get("schema_version") != 1:
                raise QualityError("coverage JSON schema_version must be 1")
            files = report.get("files")
            counts = report.get("counts")
        elif config.get("format") == "cobertura":
            document = ET.parse(path).getroot()
            if document.tag != "coverage":
                raise QualityError("Cobertura root must be coverage")
            files = [node.get("filename") for node in document.findall(".//class")]
            counts = {
                "lines_covered": int(document.attrib["lines-covered"]),
                "lines_valid": int(document.attrib["lines-valid"]),
                "branches_covered": int(document.attrib["branches-covered"]),
                "branches_valid": int(document.attrib["branches-valid"]),
            }
        else:
            raise QualityError("coverage format must be json or cobertura")
    except (OSError, ET.ParseError, KeyError, ValueError) as error:
        raise QualityError(f"invalid coverage report {path}: {error}") from error
    if (
        not isinstance(files, list)
        or not all(isinstance(item, str) for item in files)
        or len(files) != len(scope)
        or set(files) != set(scope)
    ):
        raise QualityError("coverage report file scope does not match configured files")
    counts = object_value(counts, "coverage counts")
    result = {"files": sorted(scope), "report": config["report"]}
    for metric in ("lines", "branches"):
        covered, total = counts.get(f"{metric}_covered"), counts.get(f"{metric}_valid")
        if type(covered) is not int or type(total) is not int or total <= 0 or not 0 <= covered <= total:
            raise QualityError(f"invalid {metric} covered/valid counts")
        threshold = config.get(f"{metric}_threshold")
        if type(threshold) not in (int, float) or not math.isfinite(threshold) or not 0 <= threshold <= 100:
            raise QualityError(f"invalid {metric} threshold")
        result[metric] = {
            "covered": covered,
            "valid": total,
            "threshold": threshold,
            "percent": covered * 100 / total,
            "passed": covered * 100 >= threshold * total,
        }
    return result


def evaluate(root: Path, scorecard: dict, revision: str, run: bool) -> dict:
    if scorecard.get("schema_version") != 1:
        raise QualityError("scorecard schema_version must be 1")
    tier = text(scorecard.get("tier"), "tier")
    if tier not in TIERS:
        raise QualityError("unknown tier")
    owner = text(scorecard.get("owner"), "owner")
    scope = text(scorecard.get("scope"), "scope")
    rules = object_value(scorecard.get("rules"), "rules")
    if set(rules) != set(RULES):
        raise QualityError(f"rules must contain exactly: {', '.join(RULES)}")
    for name, (rule_tier, kind) in RULES.items():
        rule = object_value(rules[name], name)
        if rule.get("status") not in ("todo", "done", "exempt"):
            raise QualityError(f"{name}: invalid status")
        if TIERS.index(rule_tier) > TIERS.index(tier) or rule["status"] == "todo":
            continue
        if rule["status"] == "exempt":
            safe_path(root, rule.get("exemption"), f"{name} exemption")
        elif kind == "review":
            safe_path(root, rule.get("evidence"), f"{name} evidence")
        elif kind == "command":
            validate_command(root, object_value(rule.get("command"), name))
        else:
            config = object_value(rule.get("coverage"), "coverage")
            validate_command(root, object_value(config.get("command"), "coverage command"))
            safe_path(root, config.get("report"), "coverage report")
            files = config.get("files")
            if not isinstance(files, list) or not files or not all(isinstance(item, str) and item for item in files):
                raise QualityError("coverage files must be a non-empty array of paths")
            if len(set(files)) != len(files):
                raise QualityError("coverage files must be unique")
            resolved_files = [safe_path(root, item, "coverage file") for item in files]
            if len(set(resolved_files)) != len(resolved_files):
                raise QualityError("coverage files must not refer to the same source")
            if any(not item.is_file() for item in resolved_files):
                raise QualityError("coverage source file does not exist")
            if config.get("format") not in ("json", "cobertura"):
                raise QualityError("coverage format must be json or cobertura")
            for metric in ("lines", "branches"):
                threshold = config.get(f"{metric}_threshold")
                if type(threshold) not in (int, float) or not math.isfinite(threshold) or not 0 <= threshold <= 100:
                    raise QualityError(f"invalid {metric} threshold")
    actual_revision = git(root, "rev-parse", "HEAD")
    if revision != actual_revision:
        raise QualityError("evaluated revision does not match HEAD")
    if git(root, "status", "--porcelain", "--untracked-files=no"):
        raise QualityError("tracked working tree is dirty; revision evidence is unverified")
    results = []
    for name, (rule_tier, kind) in RULES.items():
        rule = object_value(rules[name], name)
        status = rule.get("status")
        if status not in ("todo", "done", "exempt"):
            raise QualityError(f"{name}: invalid status")
        item = {"rule": name, "tier": rule_tier, "declared": status}
        item["required"] = TIERS.index(rule_tier) <= TIERS.index(tier)
        if status == "todo":
            item["status"] = "todo"
        elif not item["required"]:
            item["status"] = "unverified: above declared tier"
        elif status == "exempt":
            path = safe_path(root, rule.get("exemption"), f"{name} exemption")
            if not path.is_file():
                item["status"] = "unverified: exemption record unavailable"
                results.append(item)
                continue
            exemption = load_json(path)
            for field in ("owner", "reason", "scope", "revision"):
                text(exemption.get(field), f"{name} exemption.{field}")
            if exemption["owner"] != owner or exemption["scope"] != scope or exemption["revision"] != revision:
                item["status"] = "unverified: exemption owner, scope, or revision mismatch"
            else:
                item["status"] = "owner-approved exemption"
                item["evidence"] = {"path": rule["exemption"], "record": exemption}
        elif kind == "review":
            path = safe_path(root, rule.get("evidence"), f"{name} evidence")
            if not path.is_file():
                item["status"] = "unverified: review evidence unavailable"
                results.append(item)
                continue
            record = load_json(path)
            item["status"] = valid_review(root, record, name, revision, scope)
            item["evidence"] = {"path": rule["evidence"], "record": record}
        elif kind == "command":
            item["evidence"] = run_command(root, object_value(rule.get("command"), name), revision, run)
            item["status"] = item["evidence"]["status"]
        else:
            config = object_value(rule.get("coverage"), "coverage")
            report_path = safe_path(root, config.get("report"), "coverage report")
            before = report_path.stat().st_mtime_ns if report_path.exists() else None
            command = run_command(root, object_value(config.get("command"), "coverage command"), revision, run)
            item["command"] = command
            if command["status"] != "machine-passed":
                item["status"] = command["status"]
            elif not report_path.is_file() or report_path.stat().st_mtime_ns == before:
                item["status"] = "unverified: coverage report was not refreshed"
            else:
                item["evidence"] = coverage_counts(root, config)
                item["status"] = (
                    "machine-passed" if all(item["evidence"][metric]["passed"] for metric in ("lines", "branches"))
                    else "failed"
                )
        results.append(item)
    if git(root, "rev-parse", "HEAD") != revision or git(root, "status", "--porcelain", "--untracked-files=no"):
        raise QualityError("a command changed the revision or tracked files; evidence is unverified")
    passed = {"machine-passed", "human-reviewed", "owner-approved exemption"}
    return {
        "schema_version": 1,
        "revision": revision,
        "scope": scope,
        "tier": tier,
        "supported": all(item["status"] in passed for item in results if item["required"]),
        "rules": results,
    }


def markdown(report: dict) -> str:
    lines = [
        "# Quality scale report", "",
        f"- Revision: `{report['revision']}`",
        f"- Scope: {report['scope']}",
        f"- Tier: {report['tier']}",
        f"- Supported: {'yes' if report['supported'] else 'no'}",
        "",
        "| Rule | Tier | Required | Result |",
        "| --- | --- | --- | --- |",
    ]
    for rule in report["rules"]:
        status = rule["status"].replace("|", "\\|").replace("\n", " ")
        lines.append(f"| {rule['rule']} | {rule['tier']} | {rule['required']} | {status} |")
        if rule["rule"] == "coverage" and "evidence" in rule:
            for metric in ("lines", "branches"):
                value = rule["evidence"][metric]
                lines.append(
                    f"| {metric} | | | {value['covered']}/{value['valid']} "
                    f"({value['percent']:.2f}%), threshold {value['threshold']}% |"
                )
    lines.extend(["", "## Evidence", ""])
    for rule in report["rules"]:
        evidence = rule.get("evidence")
        if evidence:
            lines.extend([f"### {rule['rule']}", "", "```json", json.dumps(evidence, indent=2), "```", ""])
    lines.extend(["Human reviews and exemptions are project assertions, not independently authenticated.", ""])
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scorecard", type=Path)
    parser.add_argument("--root", type=Path, default=Path.cwd())
    parser.add_argument("--revision", required=True, help="full HEAD commit hash to evaluate")
    parser.add_argument("--run", action="store_true", help="authorize execution of scorecard commands")
    parser.add_argument("--mode", choices=("gate", "advisory"), default="gate")
    parser.add_argument("--json-report", type=Path)
    parser.add_argument("--markdown-report", type=Path)
    args = parser.parse_args()
    try:
        root = args.root.resolve(strict=True)
        paths = [path for path in (args.json_report, args.markdown_report) if path is not None]
        if len({path.resolve() for path in paths}) != len(paths):
            raise QualityError("report paths must be distinct")
        for path in paths:
            if path.exists() or path.is_symlink():
                raise QualityError(f"report already exists: {path}")
            if not path.parent.is_dir():
                raise QualityError(f"report parent does not exist: {path.parent}")
        report = evaluate(root, load_json(args.scorecard), args.revision, args.run)
        outputs = (
            (args.json_report, json.dumps(report, indent=2, ensure_ascii=False) + "\n"),
            (args.markdown_report, markdown(report)),
        )
        for path, content in outputs:
            if path is not None:
                with path.open("x", encoding="utf-8", newline="\n") as output:
                    output.write(content)
        print(markdown(report))
    except (QualityError, OSError) as error:
        print(f"quality scale: {error}", file=sys.stderr)
        return 2
    for rule in report["rules"]:
        if rule.get("command", {}).get("execution_error") or rule.get("evidence", {}).get("execution_error"):
            return 2
    return 0 if report["supported"] or args.mode == "advisory" else 1


if __name__ == "__main__":
    sys.exit(main())
