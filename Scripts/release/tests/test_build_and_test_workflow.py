"""Structure tests for .github/workflows/build-and-test.yml (Story 11.3)."""

from __future__ import annotations

from pathlib import Path

import yaml

PROJECT_ROOT = Path(__file__).resolve().parents[3]
BUILD_AND_TEST_WORKFLOW = PROJECT_ROOT / ".github" / "workflows" / "build-and-test.yml"
RELEASE_WORKFLOW = PROJECT_ROOT / ".github" / "workflows" / "release.yml"


def _load_workflow(path: Path) -> dict:
    return yaml.safe_load(path.read_text(encoding="utf-8"))


def test_build_and_test_workflow_structure():
    workflow_text = BUILD_AND_TEST_WORKFLOW.read_text(encoding="utf-8")
    workflow = _load_workflow(BUILD_AND_TEST_WORKFLOW)
    triggers = workflow.get("on") or workflow.get(True) or {}

    assert "push" in triggers
    assert triggers["push"]["branches"] == ["main"]
    assert "pull_request" in triggers
    assert triggers["pull_request"]["branches"] == ["main"]
    pr_types = triggers["pull_request"]["types"]
    assert "ready_for_review" in pr_types
    assert "synchronize" in pr_types
    assert "labeled" in pr_types

    jobs = workflow["jobs"]
    assert set(jobs) >= {
        "release-script-tests",
        "quality-gate",
        "resolve-ci-tier",
        "build-and-test",
        "ci-success",
    }

    assert jobs["resolve-ci-tier"]["needs"] == [
        "release-script-tests",
        "quality-gate",
    ]
    assert "matrix" in jobs["resolve-ci-tier"]["outputs"]
    assert "tier" in jobs["resolve-ci-tier"]["outputs"]

    assert (PROJECT_ROOT / "Scripts" / "quality" / "requirements.txt").is_file()
    assert (PROJECT_ROOT / "Scripts" / "quality" / "lint_touched.py").is_file()
    assert (PROJECT_ROOT / "Scripts" / "quality" / "run_quality_gate.sh").is_file()
    assert (PROJECT_ROOT / "Scripts" / "quality" / "run_script_tests.sh").is_file()

    quality_gate = jobs["quality-gate"]
    quality_runs = [
        step.get("run", "")
        for step in quality_gate["steps"]
        if isinstance(step, dict) and "run" in step
    ]
    assert any(
        "pip install -r Scripts/quality/requirements.txt" in run for run in quality_runs
    )
    assert any("Scripts/quality/run_quality_gate.sh" in run for run in quality_runs)
    assert any("--lint-only" in run for run in quality_runs)

    release_script_runs = [
        step.get("run", "")
        for step in jobs["release-script-tests"]["steps"]
        if isinstance(step, dict) and "run" in step
    ]
    assert any(
        "Scripts/quality/run_script_tests.sh" in run for run in release_script_runs
    )

    build_job = jobs["build-and-test"]
    assert build_job["needs"] == [
        "release-script-tests",
        "quality-gate",
        "resolve-ci-tier",
    ]
    assert build_job.get("if") == "needs.resolve-ci-tier.outputs.tier != 'docs'"
    assert "fromJSON(needs.resolve-ci-tier.outputs.matrix)" in str(
        build_job["strategy"]["matrix"]
    )
    assert build_job["strategy"]["fail-fast"] is False

    ci_success = jobs["ci-success"]
    assert ci_success["name"] == "ci-success"
    assert ci_success["needs"] == [
        "release-script-tests",
        "quality-gate",
        "resolve-ci-tier",
        "build-and-test",
    ]
    ci_success_if = str(ci_success.get("if") or "")
    assert "always()" in ci_success_if
    assert "cancelled()" in ci_success_if
    assert "needs.build-and-test.result == 'success'" not in ci_success_if
    gate_runs = [
        step.get("run", "")
        for step in ci_success["steps"]
        if isinstance(step, dict) and "run" in step
    ]
    assert gate_runs, "ci-success must fail in a step, not by skipping the job"
    gate_script = "\n".join(gate_runs)
    assert "exit 1" in gate_script
    assert '[ "${BUILD_AND_TEST}" = "skipped" ] && [ "${TIER}" = "docs" ]' in gate_script

    assert "macos-debug-arm64" in workflow_text
    assert "windows-debug" in workflow_text
    assert "linux-debug" in workflow_text
    assert "MC_BUILD_TESTS=ON" in workflow_text
    assert "USER_COPY_TO_SYSTEM_FOLDERS=OFF" in workflow_text
    assert "USER_COPY_TO_ARTEFACTS_DIR=OFF" in workflow_text
    # PR CI must link real formats (SharedCode-only Matrix-Control is not enough).
    assert "Matrix-Control_VST3" in workflow_text
    assert "Matrix-Control_Standalone" in workflow_text
    assert "Matrix-Control_AU" in workflow_text
    assert "Matrix-Control_Tests" in workflow_text
    assert "targets+=(Matrix-Control_AU)" in workflow_text
    assert "--target \"${targets[@]}\"" in workflow_text
    assert "--target Matrix-Control Matrix-Control_Tests" not in workflow_text
    assert 'matrix.os }}" = "macos-latest"' in workflow_text


def test_release_workflow_tag_only_and_unsigned():
    """Release stays tag-triggered (not PR) and ships without Apple notarization."""
    release_text = RELEASE_WORKFLOW.read_text(encoding="utf-8")
    release = _load_workflow(RELEASE_WORKFLOW)
    triggers = release.get("on") or release.get(True) or {}

    assert "pull_request" not in triggers
    assert "tags" in triggers["push"]
    assert "v*.*.*" in triggers["push"]["tags"]
    assert set(release["jobs"]) == {"validate-tag", "build", "publish"}
    assert "notarytool submit" not in release_text
    assert "adhoc_sign_macos_bundles.py" in release_text
    assert "Require macOS signing secrets" not in release_text


def test_resolve_tier_logic_documented_in_workflow():
    workflow_text = BUILD_AND_TEST_WORKFLOW.read_text(encoding="utf-8")
    assert "ci-full" in workflow_text
    assert "ready_for_review" in workflow_text
    assert "gh pr view" in workflow_text
    assert "GH_TOKEN" in workflow_text
    assert 'any(. == "ci-full")' in workflow_text
    assert "Scripts/ci/resolve_ci_tier.py" in workflow_text
    assert "Docs-only tier" in workflow_text or "docs-only" in workflow_text.lower()
    assert "git diff --name-only" in workflow_text
    assert "--paths-file" in workflow_text
    assert "BEFORE_SHA" in workflow_text
    assert "BASE_REF" in workflow_text
    assert "Resolved CI tier:" in workflow_text


def test_resolve_ci_tier_script_exists():
    script = PROJECT_ROOT / "Scripts" / "ci" / "resolve_ci_tier.py"
    assert script.is_file()
    text = script.read_text(encoding="utf-8")
    assert "Documentation/" in text
    assert "CONTRIBUTING.md" in text
    assert 'return "docs"' in text
    assert "fail-closed" in text or "fail closed" in text.lower()
