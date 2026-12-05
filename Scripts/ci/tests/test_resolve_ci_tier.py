"""Unit tests for Scripts/ci/resolve_ci_tier.py."""

from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

import pytest

PROJECT_ROOT = Path(__file__).resolve().parents[3]
MODULE_PATH = PROJECT_ROOT / "Scripts" / "ci" / "resolve_ci_tier.py"


def _load_module():
    spec = importlib.util.spec_from_file_location("resolve_ci_tier_under_test", MODULE_PATH)
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = mod
    spec.loader.exec_module(mod)
    return mod


@pytest.fixture(scope="module")
def resolve_mod():
    return _load_module()


@pytest.mark.parametrize(
    "path,expected",
    [
        ("Documentation/Users/Manuals/fr.md", True),
        ("_bmad/custom/clarity-bar-fr.md", True),
        ("_bmad-output/implementation-artifacts/spec-x.md", True),
        (".cursor/rules/build-communication.mdc", True),
        ("CONVENTIONS.md", True),
        ("CONTRIBUTING.md", True),
        ("README.md", True),
        ("CHANGELOG.md", True),
        ("LICENSE", True),
        ("matrix-control.png", True),
        ("hero.JPG", False),  # root globs are case-sensitive
        ("Assets/shot.png", False),
        ("Source/Core/PluginProcessor.cpp", False),
        ("Tests/Core/Foo.cpp", False),
        ("Scripts/quality/lint_touched.py", False),
        ("CMakeLists.txt", False),
        (".github/workflows/build-and-test.yml", False),
        ("Tools/SkinDesigner/main.cpp", False),
        ("nested/README.md", False),
        ("./Documentation/a.md", True),
        ("Documentation\\Users\\a.md", True),
    ],
)
def test_is_docs_only_path(resolve_mod, path: str, expected: bool):
    assert resolve_mod.is_docs_only_path(path) is expected


def test_is_docs_only_all_allowlisted(resolve_mod):
    assert resolve_mod.is_docs_only(
        [
            "Documentation/Users/a.md",
            "README.md",
            "CONVENTIONS.md",
            "_bmad/custom/config.toml",
        ]
    )


def test_is_docs_only_rejects_mixed(resolve_mod):
    assert not resolve_mod.is_docs_only(
        [
            "Documentation/Users/a.md",
            "Source/Core/PluginProcessor.cpp",
        ]
    )


def test_is_docs_only_empty_paths_fail_closed(resolve_mod):
    assert not resolve_mod.is_docs_only([])


def test_draft_docs_is_docs_not_fast(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["Documentation/Users/Manuals/x.md"],
            event_name="pull_request",
            is_draft=True,
            action="synchronize",
            has_ci_full=False,
        )
        == "docs"
    )


def test_empty_paths_on_pr_is_full_not_docs(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=[],
            event_name="pull_request",
            is_draft=False,
            action="ready_for_review",
            has_ci_full=False,
        )
        == "full"
    )


def test_docs_tier_even_when_ready_for_review(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["Documentation/Users/Manuals/x.md"],
            event_name="pull_request",
            is_draft=False,
            action="ready_for_review",
            has_ci_full=False,
        )
        == "docs"
    )


def test_ci_full_overrides_docs(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["README.md"],
            event_name="pull_request",
            is_draft=True,
            action="synchronize",
            has_ci_full=True,
        )
        == "full"
    )


def test_draft_code_stays_fast(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["Source/Core/PluginProcessor.cpp"],
            event_name="pull_request",
            is_draft=True,
            action="synchronize",
            has_ci_full=False,
        )
        == "fast"
    )


def test_ready_code_stays_full(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["Source/Core/PluginProcessor.cpp"],
            event_name="pull_request",
            is_draft=False,
            action="ready_for_review",
            has_ci_full=False,
        )
        == "full"
    )


def test_push_docs_is_docs(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["Documentation/Devs/notes.md"],
            event_name="push",
            is_draft=False,
            action="",
            has_ci_full=False,
        )
        == "docs"
    )


def test_push_root_png_is_docs(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["matrix-control.png"],
            event_name="push",
            is_draft=False,
            action="",
            has_ci_full=False,
        )
        == "docs"
    )


def test_push_code_is_full(resolve_mod):
    assert (
        resolve_mod.resolve_tier(
            paths=["CMakeLists.txt"],
            event_name="push",
            is_draft=False,
            action="",
            has_ci_full=False,
        )
        == "full"
    )


def test_cli_writes_github_output(tmp_path, resolve_mod):
    paths_file = tmp_path / "paths.txt"
    paths_file.write_text("Documentation/a.md\nREADME.md\n", encoding="utf-8")
    out = tmp_path / "github_output"
    rc = resolve_mod.main(
        [
            "--paths-file",
            str(paths_file),
            "--event",
            "pull_request",
            "--draft",
            "false",
            "--action",
            "ready_for_review",
            "--ci-full",
            "false",
            "--github-output",
            str(out),
        ]
    )
    assert rc == 0
    assert "tier=docs\n" in out.read_text(encoding="utf-8")
