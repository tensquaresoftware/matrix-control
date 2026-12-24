"""Unit tests for Scripts/release/prepare_release.py helpers."""

from __future__ import annotations

import hashlib
import importlib.util
import subprocess
import sys
from pathlib import Path
from unittest.mock import patch

import pytest
import yaml

PROJECT_ROOT = Path(__file__).resolve().parents[3]
PREPARE_RELEASE = PROJECT_ROOT / "Scripts" / "release" / "prepare_release.py"
RELEASE_WORKFLOW = PROJECT_ROOT / ".github" / "workflows" / "release.yml"


def _load_prepare_release():
    spec = importlib.util.spec_from_file_location("prepare_release", PREPARE_RELEASE)
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    sys.modules["prepare_release"] = module
    spec.loader.exec_module(module)
    return module


@pytest.fixture(scope="module")
def prepare_release():
    return _load_prepare_release()


@pytest.mark.parametrize(
    ("tag", "base", "suffix"),
    [
        ("v1.0.0", "1.0.0", ""),
        ("v1.0.0-rc1", "1.0.0", "rc1"),
        ("v0.2.0-alpha", "0.2.0", "alpha"),
        ("v0.0.66-alpha-pre-bmad", "0.0.66", "alpha-pre-bmad"),
    ],
)
def test_parse_version_from_tag(prepare_release, tag, base, suffix):
    parsed = prepare_release.parse_version_from_tag(tag)
    assert parsed.base_version == base
    assert parsed.suffix == suffix
    assert parsed.display_version == (base if not suffix else f"{base}-{suffix}")


@pytest.mark.parametrize(
    ("tag", "expected"),
    [
        ("v1.0.0", False),
        ("v1.0.0-rc1", True),
        ("v0.2.0-alpha", True),
        ("v2.3.4-alpha.1", True),
    ],
)
def test_is_prerelease_tag(prepare_release, tag, expected):
    assert prepare_release.is_prerelease_tag(tag) is expected


def test_validate_tag_rejects_invalid(prepare_release):
    with pytest.raises(ValueError):
        prepare_release.parse_version_from_tag("not-a-tag")


def _write_cmake_lists(root: Path, *, version: str, suffix: str) -> None:
    root.mkdir(parents=True, exist_ok=True)
    (root / "CMakeLists.txt").write_text(
        "\n".join(
            [
                f"project(Matrix-Control VERSION {version})",
                f'set(MATRIX_CONTROL_PRERELEASE_SUFFIX "{suffix}"',
                '    CACHE STRING "Pre-release suffix")',
            ]
        ),
        encoding="utf-8",
    )


def test_validate_tag_against_cmake_success(prepare_release, tmp_path):
    _write_cmake_lists(tmp_path, version="1.0.0", suffix="rc1")
    (tmp_path / "CHANGELOG.md").write_text(
        "## [1.0.0-rc1] - 2026-12-25\n\n- Something.\n", encoding="utf-8"
    )
    parsed = prepare_release.validate_tag_against_cmake("v1.0.0-rc1", root=tmp_path)
    assert parsed.display_version == "1.0.0-rc1"


def test_validate_tag_against_cmake_requires_changelog_section(prepare_release, tmp_path):
    _write_cmake_lists(tmp_path, version="1.0.0", suffix="rc1")
    (tmp_path / "CHANGELOG.md").write_text("## [Unreleased]\n\n- x\n", encoding="utf-8")
    with pytest.raises(SystemExit, match="CHANGELOG"):
        prepare_release.validate_tag_against_cmake("v1.0.0-rc1", root=tmp_path)


def test_validate_tag_against_cmake_version_mismatch(prepare_release, tmp_path):
    _write_cmake_lists(tmp_path, version="1.0.0", suffix="")
    with pytest.raises(SystemExit, match="does not match"):
        prepare_release.validate_tag_against_cmake("v2.0.0", root=tmp_path)


def test_validate_tag_against_cmake_suffix_mismatch(prepare_release, tmp_path):
    _write_cmake_lists(tmp_path, version="1.0.0", suffix="alpha")
    with pytest.raises(SystemExit, match="suffix"):
        prepare_release.validate_tag_against_cmake("v1.0.0-rc1", root=tmp_path)


def test_verify_release_requires_all_platform_archives(prepare_release, tmp_path, capsys):
    release_dir = tmp_path / "1.0.0"
    release_dir.mkdir()
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=release_dir)
    linux_zip = release_dir / "Matrix-Control-v1.0.0-Linux.zip"
    linux_zip.write_bytes(b"zip")
    (release_dir / "RELEASE_NOTES.md").write_text("# Notes", encoding="utf-8")
    digest = hashlib.sha256(linux_zip.read_bytes()).hexdigest()
    (release_dir / "SHA256SUMS.txt").write_text(
        f"{digest}  {linux_zip.name}\n",
        encoding="utf-8",
    )

    with pytest.raises(SystemExit):
        prepare_release.verify_release(paths)

    captured = capsys.readouterr()
    assert "Missing required platform archives" in captured.out
    assert "macOS-arm64" in captured.out
    assert "macOS-x86_64" in captured.out


def test_required_archive_names_include_both_macos_arches(prepare_release, tmp_path):
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=tmp_path)
    names = paths.required_archive_names()
    assert names == {
        "Matrix-Control-v1.0.0-Linux.zip",
        "Matrix-Control-v1.0.0-Windows.zip",
        "Matrix-Control-v1.0.0-macOS-arm64.zip",
        "Matrix-Control-v1.0.0-macOS-x86_64.zip",
    }


def test_verify_release_fails_when_intel_macos_zip_missing(
    prepare_release, tmp_path, capsys
):
    release_dir = tmp_path / "1.0.0"
    release_dir.mkdir()
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=release_dir)
    for suffix in ("macOS-arm64", "Windows", "Linux"):
        (release_dir / f"Matrix-Control-v1.0.0-{suffix}.zip").write_bytes(b"zip")
    (release_dir / "RELEASE_NOTES.md").write_text("# Notes", encoding="utf-8")
    lines = []
    for path in sorted(release_dir.glob("*.zip")):
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        lines.append(f"{digest}  {path.name}")
    (release_dir / "SHA256SUMS.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")

    with pytest.raises(SystemExit):
        prepare_release.verify_release(paths)

    captured = capsys.readouterr()
    assert "macOS-x86_64" in captured.out


def test_status_lists_both_macos_archives(prepare_release, tmp_path, capsys):
    release_dir = tmp_path / "1.0.0"
    release_dir.mkdir()
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=release_dir)
    (release_dir / "Matrix-Control-v1.0.0-macOS-arm64.zip").write_bytes(b"arm")
    prepare_release.status(paths)
    captured = capsys.readouterr()
    assert "macOS-arm64" in captured.out
    assert "macOS-x86_64" in captured.out
    assert "[OK]" in captured.out
    assert "[ ]" in captured.out


def test_discover_artefact_paths_rejects_empty_bundle(prepare_release, tmp_path):
    root = tmp_path / "artefacts"
    vst3 = root / "VST3" / "Matrix-Control.vst3"
    standalone = root / "Standalone" / "Matrix-Control"
    vst3.mkdir(parents=True)
    standalone.mkdir(parents=True)

    with pytest.raises(SystemExit, match="empty bundle"):
        prepare_release.discover_artefact_paths("linux", artefacts_root=root)


def test_discover_artefact_paths_rejects_macos_shell_without_binaries(
    prepare_release, tmp_path
):
    """JUCE may create .vst3/.app/.component shells with Contents/ before link."""
    root = tmp_path / "artefacts"
    for rel in (
        "VST3/Matrix-Control.vst3/Contents",
        "Standalone/Matrix-Control.app/Contents",
        "AU/Matrix-Control.component/Contents",
    ):
        (root / rel).mkdir(parents=True)

    with pytest.raises(SystemExit, match="empty bundle"):
        prepare_release.discover_artefact_paths("macos", artefacts_root=root)


def _make_docs_project(root: Path, *, skip: str | None = None) -> Path:
    """Create a stub project tree with the release docs and a tiny Test-Data tree."""
    project = root / "project"
    for relative, _arcname in _load_prepare_release().RELEASE_DOCS:
        if relative == skip:
            continue
        path = project / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(f"doc:{relative}".encode("utf-8"))
    test_data = project / "Documentation/Users/Beta/Test-Data"
    for relative in (
        "Patches/m1kp/Pad 001.m1kp",
        "Patches/syx/ALIVE.syx",
        "Masters/syx/Master 1.syx",
        "Masters/m1km/Master 1.m1km",
        ".DS_Store",
    ):
        path = test_data / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(b"data")
    return project


EXPECTED_DOC_ARCNAMES = (
    "Matrix-Control - Manuel Utilisateur.pdf",
    "Matrix-Control - User Manual.pdf",
    "Oberheim Matrix-1000 - Factory Patch Names.pdf",
)


def _make_windows_artefacts(root: Path) -> Path:
    artefacts = root / "artefacts"
    vst3_bin = artefacts / "VST3" / "Matrix-Control.vst3" / "Contents" / "x86_64-win" / "Matrix-Control.vst3"
    vst3_bin.parent.mkdir(parents=True)
    vst3_bin.write_bytes(b"win-vst3")
    exe = artefacts / "Standalone" / "Matrix-Control.exe"
    exe.parent.mkdir(parents=True)
    exe.write_bytes(b"win-exe")
    return artefacts


def test_pack_platform_keeps_distinct_macos_bundle_roots(prepare_release, tmp_path):
    """AU / VST3 / Standalone all have Contents/; zip must keep each bundle name."""
    import zipfile

    root = tmp_path / "artefacts"
    payloads = {
        "VST3/Matrix-Control.vst3/Contents/MacOS/plugin": b"vst3-bin",
        "AU/Matrix-Control.component/Contents/MacOS/plugin": b"au-bin",
        "Standalone/Matrix-Control.app/Contents/MacOS/Matrix-Control": b"app-bin",
    }
    for rel, data in payloads.items():
        path = root / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)

    release_dir = tmp_path / "1.0.0-alpha.3"
    paths = prepare_release.ReleasePaths(version="1.0.0-alpha.3", release_dir=release_dir)
    archive = prepare_release.pack_platform(
        paths,
        "macos",
        artefacts_root=root,
        arch="arm64",
        force=True,
        project_root=_make_docs_project(tmp_path),
    )

    with zipfile.ZipFile(archive) as zf:
        names = set(zf.namelist())
        readme = zf.read("README.txt").decode("utf-8")
        license_txt = zf.read("LICENSE.txt").decode("utf-8")

    assert "README.txt" in names
    assert "LICENSE.txt" in names
    assert "Matrix-Control.vst3/Contents/MacOS/plugin" in names
    assert "Matrix-Control.component/Contents/MacOS/plugin" in names
    assert "Matrix-Control.app/Contents/MacOS/Matrix-Control" in names
    # Flattened Contents/ collision must not occur.
    assert "Contents/MacOS/plugin" not in names
    assert "Contents/MacOS/Matrix-Control" not in names
    assert "1.0.0-alpha.3" in readme
    assert "FRANÇAIS" in readme
    assert "ENGLISH" in readme
    assert readme.index("ENGLISH") < readme.index("FRANÇAIS")
    assert "French version is available further down" in readme
    assert "ASIO" in readme
    assert "Steinberg Media Technologies GmbH" in readme
    assert "Steinberg Media Technologies GmbH" in license_txt
    assert license_txt.index("ENGLISH") < license_txt.index("FRANÇAIS")
    assert "French version is available further down" in license_txt
    assert "PolyForm Noncommercial" in license_txt
    assert "Additional End-User Grant" in license_txt
    assert "Concession supplémentaire" in license_txt


def test_pack_platform_keeps_windows_vst3_bundle_root(prepare_release, tmp_path):
    import zipfile

    root = tmp_path / "artefacts"
    vst3_bin = root / "VST3" / "Matrix-Control.vst3" / "Contents" / "x86_64-win" / "Matrix-Control.vst3"
    vst3_bin.parent.mkdir(parents=True)
    vst3_bin.write_bytes(b"win-vst3")
    exe = root / "Standalone" / "Matrix-Control.exe"
    exe.parent.mkdir(parents=True)
    exe.write_bytes(b"win-exe")

    release_dir = tmp_path / "1.0.0-alpha.3"
    paths = prepare_release.ReleasePaths(version="1.0.0-alpha.3", release_dir=release_dir)
    archive = prepare_release.pack_platform(
        paths,
        "windows",
        artefacts_root=root,
        force=True,
        project_root=_make_docs_project(tmp_path),
    )

    with zipfile.ZipFile(archive) as zf:
        names = set(zf.namelist())

    assert "Matrix-Control.vst3/Contents/x86_64-win/Matrix-Control.vst3" in names
    assert "Matrix-Control.exe" in names
    assert "Contents/x86_64-win/Matrix-Control.vst3" not in names


def test_pack_platform_includes_docs_and_test_data(prepare_release, tmp_path):
    import zipfile

    artefacts = _make_windows_artefacts(tmp_path)
    project = _make_docs_project(tmp_path)
    release_dir = tmp_path / "1.0.0-beta.1"
    paths = prepare_release.ReleasePaths(version="1.0.0-beta.1", release_dir=release_dir)
    archive = prepare_release.pack_platform(
        paths, "windows", artefacts_root=artefacts, force=True, project_root=project
    )

    assert archive.name == "Matrix-Control-v1.0.0-beta.1-Windows.zip"
    with zipfile.ZipFile(archive) as zf:
        names = set(zf.namelist())

    for arcname in EXPECTED_DOC_ARCNAMES:
        assert arcname in names
    assert "README.txt" in names
    assert "LICENSE.txt" in names
    assert "Matrix-Control.exe" in names
    assert "Test-Data/Patches/m1kp/Pad 001.m1kp" in names
    assert "Test-Data/Patches/syx/ALIVE.syx" in names
    assert "Test-Data/Masters/syx/Master 1.syx" in names
    assert "Test-Data/Masters/m1km/Master 1.m1km" in names
    assert not any(".DS_Store" in name for name in names)
    assert not any(name.endswith(".template.txt") for name in names)
    # Source file names must not leak into the archive root.
    assert "Matrix-Control-Guide-de-tests-beta.txt" not in names
    assert "Matrix-Control - Checklist.txt" not in names
    assert "Matrix-Control - Liste de vérification.txt" not in names
    assert "Matrix-Control - Beta Test Guide.txt" not in names
    assert "Matrix-Control - Guide de tests bêta.txt" not in names


@pytest.mark.parametrize(
    "missing_relative",
    [relative for relative, _ in _load_prepare_release().RELEASE_DOCS],
)
def test_pack_platform_fails_when_doc_missing(prepare_release, tmp_path, missing_relative):
    artefacts = _make_windows_artefacts(tmp_path)
    project = _make_docs_project(tmp_path, skip=missing_relative)
    release_dir = tmp_path / "1.0.0"
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=release_dir)

    with pytest.raises(SystemExit, match="Missing release documentation"):
        prepare_release.pack_platform(
            paths, "windows", artefacts_root=artefacts, force=True, project_root=project
        )
    assert not paths.platform_archive("windows").exists()


@pytest.mark.parametrize("variant", ["absent", "empty", "only-hidden"])
def test_pack_platform_fails_when_test_data_missing(prepare_release, tmp_path, variant):
    import shutil

    artefacts = _make_windows_artefacts(tmp_path)
    project = _make_docs_project(tmp_path)
    test_data = project / "Documentation/Users/Beta/Test-Data"
    shutil.rmtree(test_data)
    if variant == "empty":
        (test_data / "Patches").mkdir(parents=True)
    elif variant == "only-hidden":
        test_data.mkdir(parents=True)
        (test_data / ".DS_Store").write_bytes(b"x")

    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=tmp_path / "1.0.0")
    with pytest.raises(SystemExit, match="Test-Data"):
        prepare_release.pack_platform(
            paths, "windows", artefacts_root=artefacts, force=True, project_root=project
        )
    assert not paths.platform_archive("windows").exists()


def test_pack_platform_fails_when_doc_empty(prepare_release, tmp_path):
    artefacts = _make_windows_artefacts(tmp_path)
    project = _make_docs_project(tmp_path)
    empty_rel = "Documentation/Users/Manuals/PDF/Matrix-Control-User-Manual.pdf"
    (project / empty_rel).write_bytes(b"")
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=tmp_path / "1.0.0")
    with pytest.raises(SystemExit, match="Missing release documentation"):
        prepare_release.pack_platform(
            paths, "windows", artefacts_root=artefacts, force=True, project_root=project
        )
    assert not paths.platform_archive("windows").exists()


def test_pack_platform_fails_when_test_data_subfolder_missing(prepare_release, tmp_path):
    import shutil

    artefacts = _make_windows_artefacts(tmp_path)
    project = _make_docs_project(tmp_path)
    shutil.rmtree(project / "Documentation/Users/Beta/Test-Data/Masters/m1km")
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=tmp_path / "1.0.0")
    with pytest.raises(SystemExit, match="Test-Data missing folder"):
        prepare_release.pack_platform(
            paths, "windows", artefacts_root=artefacts, force=True, project_root=project
        )
    assert not paths.platform_archive("windows").exists()


def test_release_docs_sources_exist_in_repo(prepare_release):
    """Tracked sources must exist; gitignored Typst PDFs are generated in CI."""
    generated = {
        "Documentation/Users/Manuals/PDF/Matrix-Control-Manuel-Utilisateur.pdf",
        "Documentation/Users/Manuals/PDF/Matrix-Control-User-Manual.pdf",
    }
    for relative, _arcname in prepare_release.RELEASE_DOCS:
        if relative in generated:
            continue
        path = PROJECT_ROOT / relative
        assert path.is_file() and path.stat().st_size > 0, relative
    test_data = PROJECT_ROOT / prepare_release.TEST_DATA_SOURCE
    real_files = [
        p
        for p in test_data.rglob("*")
        if p.is_file() and not any(part.startswith(".") for part in p.relative_to(test_data).parts)
    ]
    assert real_files
    for prefix in prepare_release.TEST_DATA_REQUIRED_PREFIXES:
        assert any(
            str(p.relative_to(test_data)).replace("\\", "/").startswith(prefix + "/")
            for p in real_files
        ), prefix


def test_compile_scripts_match_release_docs_pdf_paths(prepare_release):
    """Typst compile OUT= paths must match the generated RELEASE_DOCS entries."""
    import re

    generated = {
        "Documentation/Users/Manuals/PDF/Matrix-Control-Manuel-Utilisateur.pdf":
            PROJECT_ROOT / "Documentation/Users/Manuals/compile-fr.sh",
        "Documentation/Users/Manuals/PDF/Matrix-Control-User-Manual.pdf":
            PROJECT_ROOT / "Documentation/Users/Manuals/compile-en.sh",
    }
    release_sources = {relative for relative, _ in prepare_release.RELEASE_DOCS}
    assert generated.keys() <= release_sources
    out_re = re.compile(r'^OUT="\$\{OUT_DIR\}/([^"]+)"\s*$', re.MULTILINE)
    for relative, script in generated.items():
        text = script.read_text(encoding="utf-8")
        match = out_re.search(text)
        assert match, script
        expected_name = Path(relative).name
        assert match.group(1) == expected_name


def test_templates_mention_zip_docs(prepare_release):
    readme = prepare_release.render_template("README_ZIP.template.txt", "1.0.0")
    notes = prepare_release.render_template("RELEASE_NOTES.template.md", "1.0.0")
    for arcname in EXPECTED_DOC_ARCNAMES:
        assert arcname in readme
    assert "Test-Data/" in readme
    assert "Test-Data/" in notes
    assert "Oberheim" in notes
    assert "manuals" in notes.lower()
    assert "checklists" not in notes.lower()


SAMPLE_CHANGELOG = """\
# Changelog

## [Unreleased]

- Pending item that must never ship in a tagged release.

## [1.0.0-beta.2] - 2026-12-09

### Fixed

- AMS-cabled MIDI ports are visible again.

## [1.0.0-beta.1] - 2026-12-04

First public beta.

### Added

- Public beta packaging.

[Unreleased]: https://example.invalid/compare/v1.0.0-beta.2...HEAD
[1.0.0-beta.1]: https://example.invalid/releases/tag/v1.0.0-beta.1
"""


def _write_changelog(tmp_path: Path, text: str = SAMPLE_CHANGELOG) -> Path:
    path = tmp_path / "CHANGELOG.md"
    path.write_text(text, encoding="utf-8")
    return path


def test_extract_changelog_section_happy_path(prepare_release, tmp_path):
    changelog = _write_changelog(tmp_path)
    section = prepare_release.extract_changelog_section("1.0.0-beta.2", changelog)
    assert "AMS-cabled MIDI ports are visible again." in section
    assert "### Fixed" in section
    assert "## [" not in section
    assert "Pending item" not in section
    assert "beta.1" not in section


def test_extract_changelog_section_last_section_drops_link_references(
    prepare_release, tmp_path
):
    changelog = _write_changelog(tmp_path)
    section = prepare_release.extract_changelog_section("1.0.0-beta.1", changelog)
    assert "Public beta packaging." in section
    assert "example.invalid" not in section


def test_extract_changelog_section_heading_without_date(prepare_release, tmp_path):
    changelog = _write_changelog(tmp_path, "## [2.0.0]\n\n- Bare heading.\n")
    assert prepare_release.extract_changelog_section("2.0.0", changelog) == "- Bare heading."


def test_extract_changelog_section_does_not_prefix_match(prepare_release, tmp_path):
    changelog = _write_changelog(tmp_path)
    with pytest.raises(SystemExit, match=r"1\.0\.0-beta"):
        prepare_release.extract_changelog_section("1.0.0-beta", changelog)


def test_extract_changelog_section_missing_version(prepare_release, tmp_path):
    changelog = _write_changelog(tmp_path)
    with pytest.raises(SystemExit, match=r"No '## \[9\.9\.9\]' section"):
        prepare_release.extract_changelog_section("9.9.9", changelog)


def test_extract_changelog_section_unreleased_only(prepare_release, tmp_path):
    changelog = _write_changelog(tmp_path, "## [Unreleased]\n\n- Something.\n")
    with pytest.raises(SystemExit, match="No '## \\[1.0.0-beta.3\\]' section"):
        prepare_release.extract_changelog_section("1.0.0-beta.3", changelog)


def test_extract_changelog_section_empty_body(prepare_release, tmp_path):
    changelog = _write_changelog(
        tmp_path, "## [1.0.0] - 2026-12-25\n\n## [0.9.0] - 2026-01-01\n\n- Old.\n"
    )
    with pytest.raises(SystemExit, match="is empty"):
        prepare_release.extract_changelog_section("1.0.0", changelog)


def test_extract_changelog_section_headings_only(prepare_release, tmp_path):
    changelog = _write_changelog(
        tmp_path, "## [1.0.0]\n\n### Added\n\n### Fixed\n\n## [0.9.0]\n\n- Old.\n"
    )
    with pytest.raises(SystemExit, match="is empty"):
        prepare_release.extract_changelog_section("1.0.0", changelog)


def test_render_template_fails_when_placeholder_missing(prepare_release):
    with pytest.raises(SystemExit, match="CHANGELOG_SECTION"):
        prepare_release.render_template(
            "README_ZIP.template.txt", "1.0.0", changelog_section="- x"
        )


def test_write_release_notes_existing_notes_still_requires_section(
    prepare_release, tmp_path
):
    changelog = _write_changelog(tmp_path)
    paths = prepare_release.ReleasePaths(
        version="1.0.0-beta.9", release_dir=tmp_path / "1.0.0-beta.9"
    )
    paths.release_dir.mkdir()
    paths.notes.write_text("existing", encoding="utf-8")
    with pytest.raises(SystemExit, match="CHANGELOG"):
        prepare_release.write_release_notes(paths, changelog_path=changelog)
    assert paths.notes.read_text(encoding="utf-8") == "existing"


def test_write_release_notes_existing_notes_kept_without_force(prepare_release, tmp_path):
    changelog = _write_changelog(tmp_path)
    paths = prepare_release.ReleasePaths(
        version="1.0.0-beta.2", release_dir=tmp_path / "1.0.0-beta.2"
    )
    paths.release_dir.mkdir()
    paths.notes.write_text("existing", encoding="utf-8")
    prepare_release.write_release_notes(paths, changelog_path=changelog)
    assert paths.notes.read_text(encoding="utf-8") == "existing"


def test_extract_changelog_section_missing_file(prepare_release, tmp_path):
    with pytest.raises(SystemExit, match="Missing changelog"):
        prepare_release.extract_changelog_section("1.0.0", tmp_path / "nope.md")


def test_write_release_notes_injects_changelog_section(prepare_release, tmp_path):
    changelog = _write_changelog(tmp_path)
    paths = prepare_release.ReleasePaths(
        version="1.0.0-beta.2", release_dir=tmp_path / "1.0.0-beta.2"
    )
    prepare_release.write_release_notes(paths, changelog_path=changelog)

    notes = paths.notes.read_text(encoding="utf-8")
    assert "{{" not in notes
    assert "# Matrix-Control 1.0.0-beta.2" in notes
    assert "## What's New" in notes
    assert "AMS-cabled MIDI ports are visible again." in notes
    assert notes.index("## What's New") < notes.index("## Install")
    assert "Test-Data/" in notes
    assert "Oberheim" in notes
    assert "manuals" in notes.lower()
    assert "checklists" not in notes.lower()


def test_write_release_notes_fails_without_section_and_writes_nothing(
    prepare_release, tmp_path
):
    changelog = _write_changelog(tmp_path)
    paths = prepare_release.ReleasePaths(
        version="1.0.0-beta.9", release_dir=tmp_path / "1.0.0-beta.9"
    )
    with pytest.raises(SystemExit, match="CHANGELOG"):
        prepare_release.write_release_notes(paths, changelog_path=changelog)
    assert not paths.notes.exists()


def test_repo_changelog_matches_cmake_ssot(prepare_release):
    """Live guard: CHANGELOG must carry a section for the CMake display version."""
    cmake = prepare_release.read_cmake_version()
    display = (
        f"{cmake.version}-{cmake.prerelease_suffix}"
        if cmake.prerelease_suffix
        else cmake.version
    )
    assert prepare_release.extract_changelog_section(display)


def test_repo_changelog_has_public_beta_sections(prepare_release):
    text = (PROJECT_ROOT / "CHANGELOG.md").read_text(encoding="utf-8")
    assert "## [Unreleased]" in text
    for version in ("1.0.0-beta.2", "1.0.0-beta.1"):
        assert prepare_release.extract_changelog_section(version)


def test_publish_ci_reuploads_when_release_exists(prepare_release, tmp_path):
    release_dir = tmp_path / "1.0.0-rc1"
    release_dir.mkdir()
    paths = prepare_release.ReleasePaths(version="1.0.0-rc1", release_dir=release_dir)

    for suffix in ("macOS-arm64", "macOS-x86_64", "Windows", "Linux"):
        (release_dir / f"Matrix-Control-v1.0.0-rc1-{suffix}.zip").write_bytes(b"zip")

    (release_dir / "RELEASE_NOTES.md").write_text("# Notes", encoding="utf-8")
    (release_dir / "SHA256SUMS.txt").write_text("deadbeef  fake\n", encoding="utf-8")

    calls: list[list[str]] = []

    def fake_run(cmd, *, cwd=None, check=True):
        calls.append([str(part) for part in cmd])
        return subprocess.CompletedProcess(cmd, 0)

    with patch.object(prepare_release, "verify_release"), patch.object(
        prepare_release, "_gh_release_exists", return_value=True
    ), patch.object(prepare_release, "_run", side_effect=fake_run):
        prepare_release.publish_ci(paths, "v1.0.0-rc1", yes=True)

    joined = [" ".join(cmd) for cmd in calls]
    assert not any("gh release create" in line for line in joined)
    assert any("gh release upload" in line for line in joined)
    assert any("--notes-file" in line for line in joined)
    assert not any(cmd[0] == "git" for cmd in calls)


def test_publish_ci_invokes_gh_not_git(prepare_release, tmp_path):
    release_dir = tmp_path / "1.0.0-rc1"
    release_dir.mkdir()
    paths = prepare_release.ReleasePaths(version="1.0.0-rc1", release_dir=release_dir)

    for suffix in ("macOS-arm64", "macOS-x86_64", "Windows", "Linux"):
        (release_dir / f"Matrix-Control-v1.0.0-rc1-{suffix}.zip").write_bytes(b"zip")

    (release_dir / "RELEASE_NOTES.md").write_text("# Notes", encoding="utf-8")
    (release_dir / "SHA256SUMS.txt").write_text("deadbeef  fake\n", encoding="utf-8")

    calls: list[list[str]] = []

    def fake_run(cmd, *, cwd=None, check=True):
        calls.append([str(part) for part in cmd])
        return subprocess.CompletedProcess(cmd, 0)

    with patch.object(prepare_release, "verify_release"), patch.object(
        prepare_release, "_gh_release_exists", return_value=False
    ), patch.object(prepare_release, "_run", side_effect=fake_run):
        prepare_release.publish_ci(paths, "v1.0.0-rc1", yes=True)

    joined = [" ".join(cmd) for cmd in calls]
    assert any("gh release create" in line for line in joined)
    assert any("--prerelease" in line for line in joined)
    assert not any(cmd[0] == "git" for cmd in calls)


def test_publish_ci_stable_release_omits_prerelease_flag(prepare_release, tmp_path):
    release_dir = tmp_path / "1.0.0"
    release_dir.mkdir()
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=release_dir)

    for suffix in ("macOS-arm64", "macOS-x86_64", "Windows", "Linux"):
        (release_dir / f"Matrix-Control-v1.0.0-{suffix}.zip").write_bytes(b"zip")
    (release_dir / "RELEASE_NOTES.md").write_text("# Notes", encoding="utf-8")
    (release_dir / "SHA256SUMS.txt").write_text("deadbeef  fake\n", encoding="utf-8")

    calls: list[list[str]] = []

    def fake_run(cmd, *, cwd=None, check=True):
        calls.append([str(part) for part in cmd])
        return subprocess.CompletedProcess(cmd, 0)

    with patch.object(prepare_release, "verify_release"), patch.object(
        prepare_release, "_gh_release_exists", return_value=False
    ), patch.object(prepare_release, "_run", side_effect=fake_run):
        prepare_release.publish_ci(paths, "v1.0.0", yes=True)

    gh_cmd = next(cmd for cmd in calls if cmd[0:3] == ["gh", "release", "create"])
    assert "--prerelease" not in gh_cmd


def test_build_gh_release_create_cmd_no_git(prepare_release, tmp_path):
    release_dir = tmp_path / "1.0.0"
    release_dir.mkdir()
    paths = prepare_release.ReleasePaths(version="1.0.0", release_dir=release_dir)
    (release_dir / "Matrix-Control-v1.0.0-Linux.zip").write_bytes(b"z")
    (release_dir / "RELEASE_NOTES.md").write_text("# Notes", encoding="utf-8")

    cmd = prepare_release.build_gh_release_create_cmd(paths, "v1.0.0", prerelease=False)
    assert cmd[0:3] == ["gh", "release", "create"]
    assert "v1.0.0" in cmd
    assert "git" not in cmd


def test_release_workflow_structure():
    workflow_text = RELEASE_WORKFLOW.read_text(encoding="utf-8")
    workflow = yaml.safe_load(workflow_text)
    triggers = workflow.get("on") or workflow.get(True) or {}

    assert "workflow_dispatch" not in triggers
    assert "pull_request" not in triggers
    assert "push" in triggers
    assert "tags" in triggers["push"]
    assert "v*.*.*" in triggers["push"]["tags"]
    assert "branches" not in triggers["push"]
    assert workflow["env"]["JUCE_VERSION"] == "9.0.7"
    assert workflow["permissions"]["contents"] == "write"
    assert workflow["concurrency"]["cancel-in-progress"] is False

    jobs = workflow["jobs"]
    assert set(jobs) == {"validate-tag", "build", "publish"}
    assert jobs["build"]["needs"] in (["validate-tag"], "validate-tag")
    assert jobs["publish"]["needs"] in (["validate-tag", "build"], ["build", "validate-tag"])
    assert jobs["validate-tag"]["timeout-minutes"] == 10
    assert jobs["build"]["timeout-minutes"] == 90
    assert jobs["publish"]["timeout-minutes"] == 20

    build_yaml = yaml.dump(jobs["build"])
    assert "macos-release-arm64" in build_yaml
    assert "macos-release-x86_64" in build_yaml
    assert "windows-release" in build_yaml
    assert "linux-release" in build_yaml
    assert "prepare_release.py" in build_yaml
    assert "pack" in build_yaml
    assert "macos-latest" in build_yaml
    assert "windows-latest" in build_yaml
    assert "ubuntu-latest" in build_yaml
    assert "macos-arm64-archive" in build_yaml
    assert "macos-x86_64-archive" in build_yaml
    assert "macOS-x86_64" in build_yaml
    assert "--arch x86_64" in workflow_text
    assert "Builds/macOS/Intel/Release" in workflow_text
    assert "MC_BUILD_TESTS=ON" in workflow_text
    assert "USER_COPY_TO_SYSTEM_FOLDERS=OFF" in workflow_text
    assert "USER_COPY_TO_ARTEFACTS_DIR=OFF" in workflow_text
    assert "fail-fast: false" in build_yaml or "fail-fast: false" in build_yaml.replace("'", '"')
    # Free distribution: ad-hoc codesign only — no Apple Developer Program / notarization.
    assert "adhoc_sign_macos_bundles.py" in workflow_text
    assert "notarytool submit" not in workflow_text
    assert "Require macOS signing secrets" not in workflow_text
    hygiene_idx = workflow_text.index("check_release_hygiene.py")
    adhoc_idx = workflow_text.index("adhoc_sign_macos_bundles.py")
    pack_idx = workflow_text.index('pack "${{ matrix.platform }}"')
    assert hygiene_idx < adhoc_idx < pack_idx

    # Gitignored Typst manuals: Install Typst + compile must live in build steps,
    # with no `if:`, shell bash, before pack — not merely as YAML text somewhere.
    build_steps = jobs["build"]["steps"]
    step_names = [step.get("name") for step in build_steps]

    def _step_index(name: str) -> int:
        assert name in step_names, name
        return step_names.index(name)

    adhoc_step_idx = _step_index("Ad-hoc codesign macOS bundles")
    typst_step_idx = _step_index("Install Typst")
    compile_step_idx = _step_index("Compile user manuals (FR + EN)")
    pack_step_idx = _step_index("Pack platform release archive")
    assert adhoc_step_idx < typst_step_idx < compile_step_idx < pack_step_idx

    typst_step = build_steps[typst_step_idx]
    assert "if" not in typst_step
    assert typst_step.get("uses", "").startswith("typst-community/setup-typst@")
    assert typst_step.get("with", {}).get("typst-version") == "0.15.1"

    compile_step = build_steps[compile_step_idx]
    assert "if" not in compile_step
    assert compile_step.get("shell") == "bash"
    compile_run = compile_step.get("run", "")
    assert "compile-fr.sh" in compile_run
    assert "compile-en.sh" in compile_run
    assert "test -s Documentation/Users/Manuals/PDF/Matrix-Control-Manuel-Utilisateur.pdf" in compile_run
    assert "test -s Documentation/Users/Manuals/PDF/Matrix-Control-User-Manual.pdf" in compile_run

    pack_step = build_steps[pack_step_idx]
    assert "if" not in pack_step
    assert pack_step.get("shell") == "bash"

    publish_yaml = yaml.dump(jobs["publish"])
    assert "prepare_release.py" in publish_yaml
    assert "finalize" in publish_yaml
    assert "publish-ci --yes" in publish_yaml
    publish_run = next(
        step.get("run", "")
        for step in jobs["publish"]["steps"]
        if step.get("name") == "Assemble release directory"
    )
    assert "macOS-arm64.zip" in publish_run
    assert "macOS-x86_64.zip" in publish_run
    assert 'artifacts/*-archive/Matrix-Control-v"${VERSION}"-*.zip' in publish_run

    validate_yaml = yaml.dump(jobs["validate-tag"])
    assert "validate-tag" in validate_yaml
    assert "prepare_release.py" in validate_yaml
