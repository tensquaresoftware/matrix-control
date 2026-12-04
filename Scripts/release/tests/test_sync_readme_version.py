"""Tests for Scripts/release/sync_readme_version.py."""

from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

import pytest

PROJECT_ROOT = Path(__file__).resolve().parents[3]
SYNC_SCRIPT = PROJECT_ROOT / "Scripts" / "release" / "sync_readme_version.py"


def _load_sync():
    spec = importlib.util.spec_from_file_location("sync_readme_version", SYNC_SCRIPT)
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    sys.modules[spec.name] = module
    spec.loader.exec_module(module)
    return module


@pytest.fixture(scope="module")
def sync_mod():
    return _load_sync()


def _write_cmake(root: Path, version: str, suffix: str) -> None:
    (root / "CMakeLists.txt").write_text(
        "\n".join(
            [
                f"project(Matrix-Control VERSION {version})",
                f'set(MATRIX_CONTROL_PRERELEASE_SUFFIX "{suffix}"',
                '    CACHE STRING "Pre-release suffix" FORCE)',
                "",
            ]
        ),
        encoding="utf-8",
    )


def _write_readme(root: Path, version_token: str) -> Path:
    path = root / "README.md"
    path.write_text(
        "\n".join(
            [
                "# Matrix-Control",
                "",
                "## Current status",
                "",
                f"**`{version_token}`** — Status blurb stays human.",
                "",
                "## Supporting the project",
                "",
                "Other **`1.2.3`** bold tokens must not be rewritten.",
                "",
            ]
        ),
        encoding="utf-8",
    )
    return path


def test_cmake_display_version_with_and_without_suffix(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    assert sync_mod.cmake_display_version(tmp_path) == "1.0.0-beta.1"

    _write_cmake(tmp_path, "1.0.0", "")
    assert sync_mod.cmake_display_version(tmp_path) == "1.0.0"


def test_readme_status_version_reads_first_token_only(sync_mod, tmp_path: Path):
    _write_readme(tmp_path, "1.0.0-beta.1")
    text = (tmp_path / "README.md").read_text(encoding="utf-8")
    assert sync_mod.readme_status_version(text) == "1.0.0-beta.1"


def test_replace_keeps_prose_and_later_tokens(sync_mod, tmp_path: Path):
    _write_readme(tmp_path, "1.0.0-alpha.6")
    text = (tmp_path / "README.md").read_text(encoding="utf-8")
    updated = sync_mod.replace_readme_status_version(text, "1.0.0-beta.1")
    assert "**`1.0.0-beta.1`** — Status blurb stays human." in updated
    assert "Other **`1.2.3`** bold tokens must not be rewritten." in updated
    assert "1.0.0-alpha.6" not in updated


def test_sync_updates_file_when_drifted(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    readme = _write_readme(tmp_path, "1.0.0-alpha.6")
    version, changed = sync_mod.sync_readme_version(tmp_path)
    assert version == "1.0.0-beta.1"
    assert changed is True
    assert "**`1.0.0-beta.1`**" in readme.read_text(encoding="utf-8")


def test_sync_noop_when_already_aligned(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    _write_readme(tmp_path, "1.0.0-beta.1")
    version, changed = sync_mod.sync_readme_version(tmp_path)
    assert version == "1.0.0-beta.1"
    assert changed is False


def test_check_passes_when_aligned(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    _write_readme(tmp_path, "1.0.0-beta.1")
    assert sync_mod.check_readme_version(tmp_path) == "1.0.0-beta.1"


def test_check_fails_when_drifted(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    _write_readme(tmp_path, "1.0.0-alpha.6")
    with pytest.raises(ValueError, match="does not match"):
        sync_mod.check_readme_version(tmp_path)


def test_check_fails_when_current_status_missing(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    (tmp_path / "README.md").write_text("# No status\n", encoding="utf-8")
    with pytest.raises(ValueError, match="Current status"):
        sync_mod.check_readme_version(tmp_path)


def test_check_fails_when_status_has_no_semver_token(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    (tmp_path / "README.md").write_text(
        "\n".join(
            [
                "## Current status",
                "",
                "Still cooking — no version token yet.",
                "",
                "## Next",
                "",
            ]
        ),
        encoding="utf-8",
    )
    with pytest.raises(ValueError, match="No bold version token"):
        sync_mod.check_readme_version(tmp_path)


def test_ignores_non_semver_bold_tokens_before_version(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    (tmp_path / "README.md").write_text(
        "\n".join(
            [
                "## Current status",
                "",
                "**`NOTE`** then **`1.0.0-alpha.6`** — blurb.",
                "",
                "## Next",
                "",
            ]
        ),
        encoding="utf-8",
    )
    version, changed = sync_mod.sync_readme_version(tmp_path)
    assert version == "1.0.0-beta.1"
    assert changed is True
    text = (tmp_path / "README.md").read_text(encoding="utf-8")
    assert "**`NOTE`**" in text
    assert "**`1.0.0-beta.1`**" in text


def test_cli_check_exit_codes(sync_mod, tmp_path: Path):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    _write_readme(tmp_path, "1.0.0-beta.1")
    assert sync_mod.main(["--check", "--root", str(tmp_path)]) == 0

    _write_readme(tmp_path, "9.9.9")
    assert sync_mod.main(["--check", "--root", str(tmp_path)]) == 1


def test_cli_sync_updates_and_is_idempotent(sync_mod, tmp_path: Path, capsys):
    _write_cmake(tmp_path, "1.0.0", "beta.1")
    _write_readme(tmp_path, "1.0.0-alpha.6")
    assert sync_mod.main(["--root", str(tmp_path)]) == 0
    out1 = capsys.readouterr().out
    assert "Updated README Current status version to 1.0.0-beta.1" in out1
    assert "**`1.0.0-beta.1`**" in (tmp_path / "README.md").read_text(encoding="utf-8")

    assert sync_mod.main(["--root", str(tmp_path)]) == 0
    out2 = capsys.readouterr().out
    assert "already 1.0.0-beta.1" in out2


def test_repo_readme_matches_cmake_ssot(sync_mod):
    """Live guard: CI / merge-ready fail if root README drifts from CMake."""
    assert sync_mod.check_readme_version(PROJECT_ROOT) == sync_mod.cmake_display_version(
        PROJECT_ROOT
    )
