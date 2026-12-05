#!/usr/bin/env python3
"""Resolve Build-and-Test CI tier from changed paths and PR draft/label state.

Tiers:
  docs — documentation / non-build paths only (skip compile matrix)
  fast — draft PR without ci-full (macOS only)
  full — ready PR, push to main, ci-full, or any non-docs path that needs build

Docs allowlist (every changed path must match; otherwise not docs):
  Documentation/**
  README* / CHANGELOG* / LICENSE* at repository root (case-sensitive)
  Root announcement / hero images (*.png, *.jpg, *.jpeg, *.webp, *.gif)
  CONVENTIONS.md, CONTRIBUTING.md
  _bmad/**
  _bmad-output/**
  .cursor/**

Anything else (Source/, Tests/, Tools/, Scripts/, CMake*, .github/workflows/**, …)
stays on the existing draft=fast / ready-or-push=full rules.
"""

from __future__ import annotations

import argparse
import fnmatch
import sys
from pathlib import Path
from typing import Iterable, Sequence

DOCS_PREFIXES: tuple[str, ...] = (
    "Documentation/",
    "_bmad/",
    "_bmad-output/",
    ".cursor/",
)

DOCS_EXACT: frozenset[str] = frozenset(
    {
        "CONVENTIONS.md",
        "CONTRIBUTING.md",
    }
)

DOCS_ROOT_GLOBS: tuple[str, ...] = (
    "README*",
    "CHANGELOG*",
    "LICENSE*",
    # README / forum announcement assets at repo root (e.g. matrix-control.png)
    "*.png",
    "*.jpg",
    "*.jpeg",
    "*.webp",
    "*.gif",
)


def normalize_repo_path(path: str) -> str:
    """Normalize a git path to forward-slash form without a leading ./."""
    cleaned = path.strip().replace("\\", "/")
    while cleaned.startswith("./"):
        cleaned = cleaned[2:]
    return cleaned


def is_docs_only_path(path: str) -> bool:
    """Return True when *path* is covered by the docs/non-build allowlist."""
    normalized = normalize_repo_path(path)
    if not normalized or normalized.endswith("/"):
        return False
    if normalized in DOCS_EXACT:
        return True
    for prefix in DOCS_PREFIXES:
        if normalized.startswith(prefix):
            return True
    if "/" not in normalized:
        for pattern in DOCS_ROOT_GLOBS:
            if fnmatch.fnmatchcase(normalized, pattern):
                return True
    return False


def is_docs_only(paths: Iterable[str]) -> bool:
    """True when every changed path is on the docs allowlist.

    An empty path list is **not** docs-only (fail-closed → caller gets
    ``full`` / ``fast``). Empty usually means the diff could not be
    collected reliably; skipping the compile matrix would be unsafe.
    Root globs (``README*``, etc.) are case-sensitive exact names.
    """
    normalized = [normalize_repo_path(p) for p in paths if p and p.strip()]
    if not normalized:
        return False
    return all(is_docs_only_path(p) for p in normalized)


def resolve_tier(
    *,
    paths: Sequence[str],
    event_name: str,
    is_draft: bool,
    action: str,
    has_ci_full: bool,
) -> str:
    """Return ``docs``, ``fast``, or ``full``."""
    if has_ci_full:
        return "full"
    if is_docs_only(paths):
        return "docs"
    if (
        event_name == "pull_request"
        and is_draft
        and action != "ready_for_review"
    ):
        return "fast"
    return "full"


def _read_paths(paths_file: Path | None, paths_args: Sequence[str]) -> list[str]:
    collected: list[str] = []
    if paths_file is not None:
        text = paths_file.read_text(encoding="utf-8")
        collected.extend(line.strip() for line in text.splitlines() if line.strip())
    collected.extend(p for p in paths_args if p and p.strip())
    return collected


def _parse_bool(value: str) -> bool:
    lowered = value.strip().lower()
    if lowered in {"1", "true", "yes", "y", "on"}:
        return True
    if lowered in {"0", "false", "no", "n", "off", ""}:
        return False
    raise argparse.ArgumentTypeError(f"expected boolean, got {value!r}")


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Resolve Matrix-Control CI tier (docs / fast / full)."
    )
    parser.add_argument(
        "--paths-file",
        type=Path,
        help="File with one changed path per line (git diff --name-only).",
    )
    parser.add_argument(
        "--path",
        action="append",
        default=[],
        dest="paths",
        help="Changed path (repeatable). Combined with --paths-file.",
    )
    parser.add_argument(
        "--event",
        default="pull_request",
        choices=("pull_request", "push"),
        help="GitHub event name.",
    )
    parser.add_argument(
        "--draft",
        type=_parse_bool,
        default=False,
        help="PR is draft (pull_request only).",
    )
    parser.add_argument(
        "--action",
        default="",
        help="github.event.action (e.g. ready_for_review).",
    )
    parser.add_argument(
        "--ci-full",
        type=_parse_bool,
        default=False,
        help="PR has label ci-full.",
    )
    parser.add_argument(
        "--github-output",
        type=Path,
        help="Write tier=<value> for GitHub Actions (default: stdout only).",
    )
    args = parser.parse_args(argv)

    paths = _read_paths(args.paths_file, args.paths)
    tier = resolve_tier(
        paths=paths,
        event_name=args.event,
        is_draft=args.draft,
        action=args.action,
        has_ci_full=args.ci_full,
    )

    print(f"tier={tier}")
    if args.github_output is not None:
        with args.github_output.open("a", encoding="utf-8") as handle:
            handle.write(f"tier={tier}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
