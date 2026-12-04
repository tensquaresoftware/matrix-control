#!/usr/bin/env python3
"""Keep README.md Current status version in sync with the CMake SSOT.

Rewrites only the bold version token under ``## Current status``; prose stays
human-edited. Use ``--check`` in tests/CI to fail on drift.
"""

from __future__ import annotations

import argparse
import importlib.util
import re
import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
PROJECT_ROOT = SCRIPT_DIR.parents[1]
README_REL = Path("README.md")
CURRENT_STATUS_HEADING = "## Current status"
# Bold-backtick semver token under Current status, e.g. **`1.0.0-beta.1`**
VERSION_TOKEN_RE = re.compile(
    r"\*\*`(\d+\.\d+\.\d+(?:-[A-Za-z0-9.-]+)?)`\*\*"
)


def _load_prepare_release():
    path = SCRIPT_DIR / "prepare_release.py"
    spec = importlib.util.spec_from_file_location("prepare_release", path)
    if spec is None or spec.loader is None:
        raise SystemExit(f"Could not load {path}")
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    spec.loader.exec_module(module)
    return module


def cmake_display_version(root: Path = PROJECT_ROOT) -> str:
    prepare_release = _load_prepare_release()
    cmake = prepare_release.read_cmake_version(root)
    if cmake.prerelease_suffix:
        return f"{cmake.version}-{cmake.prerelease_suffix}"
    return cmake.version


def _current_status_body_start(text: str) -> int:
    heading = f"{CURRENT_STATUS_HEADING}\n"
    idx = text.find(heading)
    if idx < 0:
        # Allow CRLF or missing trailing newline after heading.
        idx = text.find(CURRENT_STATUS_HEADING)
        if idx < 0:
            raise ValueError(f"Missing {CURRENT_STATUS_HEADING!r} in README.md")
        return idx + len(CURRENT_STATUS_HEADING)
    return idx + len(heading)


def readme_status_version(readme_text: str) -> str:
    start = _current_status_body_start(readme_text)
    # Only scan until the next level-2 heading so other bold tokens cannot match.
    rest = readme_text[start:]
    next_h2 = re.search(r"\n## ", rest)
    section = rest if next_h2 is None else rest[: next_h2.start()]
    match = VERSION_TOKEN_RE.search(section)
    if match is None:
        raise ValueError(
            f"No bold version token (**`X.Y.Z[-suffix]`**) under {CURRENT_STATUS_HEADING}"
        )
    return match.group(1)


def replace_readme_status_version(readme_text: str, new_version: str) -> str:
    start = _current_status_body_start(readme_text)
    rest = readme_text[start:]
    next_h2 = re.search(r"\n## ", rest)
    section = rest if next_h2 is None else rest[: next_h2.start()]
    match = VERSION_TOKEN_RE.search(section)
    if match is None:
        raise ValueError(
            f"No bold version token (**`X.Y.Z[-suffix]`**) under {CURRENT_STATUS_HEADING}"
        )
    # Replace only the first token in the Current status section.
    absolute_start = start + match.start(1)
    absolute_end = start + match.end(1)
    return readme_text[:absolute_start] + new_version + readme_text[absolute_end:]


def check_readme_version(root: Path = PROJECT_ROOT) -> str:
    """Return display version when README matches CMake; raise ValueError on drift."""
    expected = cmake_display_version(root)
    readme_path = root / README_REL
    text = readme_path.read_text(encoding="utf-8")
    found = readme_status_version(text)
    if found != expected:
        raise ValueError(
            f"README Current status version {found!r} does not match "
            f"CMake display version {expected!r}"
        )
    return expected


def sync_readme_version(root: Path = PROJECT_ROOT) -> tuple[str, bool]:
    """Write CMake display version into README. Returns (version, changed)."""
    expected = cmake_display_version(root)
    readme_path = root / README_REL
    text = readme_path.read_text(encoding="utf-8")
    updated = replace_readme_status_version(text, expected)
    changed = updated != text
    if changed:
        readme_path.write_text(updated, encoding="utf-8")
    return expected, changed


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=(
            "Sync or check README.md Current status version against CMakeLists.txt"
        )
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Fail with exit code 1 if README version drifts from CMake (no write)",
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=PROJECT_ROOT,
        help="Project root (default: repository root inferred from this script)",
    )
    args = parser.parse_args(argv)
    root = args.root.resolve()

    try:
        if args.check:
            version = check_readme_version(root)
            print(f"README Current status version OK: {version}")
            return 0
        version, changed = sync_readme_version(root)
        if changed:
            print(f"Updated README Current status version to {version}")
        else:
            print(f"README Current status version already {version}")
        return 0
    except ValueError as exc:
        print(str(exc), file=sys.stderr)
        return 1
    except SystemExit:
        raise
    except Exception as exc:  # noqa: BLE001 — CLI surface
        print(f"error: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
