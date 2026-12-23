#!/usr/bin/env python3
#==============================================================================
# Copyright (c) 2026 Kritva Robotics Private Limited.
# SPDX-License-Identifier: Apache-2.0
#
# File        : test_check_version_tag.py
# Description : Self-test of check_version_tag.py: matching, mismatching and ignored tags, and version drift.
#
# Component   : Kritva Core
# Module      : Release
# Layer       : Development Infrastructure
#
# Requirements: N/A - audit finding KCI-CORE-04
# API         : unittest
#
# Author      : KritvaOS Core Team
# Created     : 23-12-2026
#==============================================================================
"""Runs check_version_tag.py as a subprocess against small temporary trees and against this repository."""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
SCRIPT = HERE / "check_version_tag.py"
REPO = HERE.parent.parent

CMAKE = "cmake_minimum_required(VERSION 3.24)\nproject(kritva-core VERSION {v} LANGUAGES CXX)\n"
README = ("IMPLEMENTED: the library at version {v} (see VERSION).\n\n"
          "```cmake\nfind_package(kritva_core {req} CONFIG REQUIRED)\n```\n")


class CheckVersionTag(unittest.TestCase):
    def tree(self, version="0.1.0", cmake_version=None, readme_version=None, request="0.1", readme=True):
        d = tempfile.TemporaryDirectory()
        self.addCleanup(d.cleanup)
        root = Path(d.name)
        (root / "VERSION").write_text(version + "\n", encoding="utf-8")
        (root / "CMakeLists.txt").write_text(CMAKE.format(v=cmake_version or version), encoding="utf-8")
        if readme:
            (root / "README.md").write_text(README.format(v=readme_version or version, req=request), encoding="utf-8")
        return root

    def run_check(self, root, *args):
        return subprocess.run([sys.executable, str(SCRIPT), "--root", str(root), *args],
                              capture_output=True, text=True)

    # Declared versions (checked on every push and pull request).
    def test_agreeing_versions_pass(self):
        r = self.run_check(self.tree())
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn("PASS", r.stdout)

    def test_version_cmake_mismatch_fails(self):
        r = self.run_check(self.tree(version="0.1.0", cmake_version="1.0.0"))
        self.assertEqual(r.returncode, 1)
        self.assertIn("CMakeLists.txt project version 1.0.0 differs from VERSION 0.1.0", r.stderr)

    def test_readme_statement_mismatch_fails(self):
        r = self.run_check(self.tree(readme_version="1.0.0"))
        self.assertEqual(r.returncode, 1)
        self.assertIn("library at version 1.0.0", r.stderr)

    def test_readme_request_refused_by_installed_version_fails(self):
        # find_package(kritva_core 1.0) against an installed 0.1.0: different MAJOR, refused.
        r = self.run_check(self.tree(request="1.0"))
        self.assertEqual(r.returncode, 1)
        self.assertIn("find_package(kritva_core 1.0)", r.stderr)

    def test_readme_request_newer_minor_fails(self):
        r = self.run_check(self.tree(request="0.2"))
        self.assertEqual(r.returncode, 1)

    def test_readme_absent_is_not_an_error(self):
        self.assertEqual(self.run_check(self.tree(readme=False)).returncode, 0)

    def test_malformed_version_fails(self):
        for bad in ("1.0", "v0.1.0", "0.1.0-rc1", "01.0.0"):
            with self.subTest(bad=bad):
                r = self.run_check(self.tree(version=bad, cmake_version="0.1.0"))
                self.assertEqual(r.returncode, 1)
                self.assertIn("MAJOR.MINOR.PATCH", r.stderr)

    def test_missing_cmake_project_version_fails(self):
        root = self.tree()
        (root / "CMakeLists.txt").write_text("project(kritva-core LANGUAGES CXX)\n", encoding="utf-8")
        self.assertEqual(self.run_check(root).returncode, 1)

    # Tags (checked on a tag push).
    def test_matching_tag_passes(self):
        r = self.run_check(self.tree(), "--tag", "v0.1.0")
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn("tag v0.1.0 matches", r.stdout)

    def test_mismatching_tag_fails(self):
        r = self.run_check(self.tree(), "--tag", "v1.0.0")
        self.assertEqual(r.returncode, 1)
        self.assertIn("must be v0.1.0", r.stderr)

    def test_old_version_would_have_failed_the_preview_tag(self):
        # Before KCI-CORE-04, VERSION was 1.0.0 while the preview tag is v0.1.0.
        r = self.run_check(self.tree(version="1.0.0", request="1.0"), "--tag", "v0.1.0")
        self.assertEqual(r.returncode, 1)
        self.assertIn("must be v1.0.0", r.stderr)

    def test_tag_without_v_prefix_is_ignored(self):
        for tag in ("kritva-core-r1.0", "kritva-core-r0.2", "release-0.1.0"):
            with self.subTest(tag=tag):
                r = self.run_check(self.tree(), "--tag", tag)
                self.assertEqual(r.returncode, 0, r.stderr)
                self.assertIn("not checked", r.stdout)

    def test_ignored_tag_still_runs_the_declared_check(self):
        r = self.run_check(self.tree(cmake_version="1.0.0"), "--tag", "kritva-core-r1.0")
        self.assertEqual(r.returncode, 1)

    def test_github_tag_ref(self):
        self.assertEqual(self.run_check(self.tree(), "--github-ref", "refs/tags/v0.1.0").returncode, 0)
        self.assertEqual(self.run_check(self.tree(), "--github-ref", "refs/tags/v0.1.1").returncode, 1)

    def test_github_branch_and_pull_refs_skip_the_tag_check(self):
        for ref in ("refs/heads/main", "refs/pull/48/merge"):
            with self.subTest(ref=ref):
                r = self.run_check(self.tree(), "--github-ref", ref)
                self.assertEqual(r.returncode, 0, r.stderr)
                self.assertIn("tag check skipped", r.stdout)

    def test_tag_and_github_ref_are_exclusive(self):
        self.assertEqual(self.run_check(self.tree(), "--tag", "v0.1.0", "--github-ref", "refs/tags/v0.1.0").returncode, 2)

    # This repository.
    def test_repository_passes(self):
        r = self.run_check(REPO)
        self.assertEqual(r.returncode, 0, r.stderr)

    def test_repository_accepts_only_its_own_v_tag(self):
        version = (REPO / "VERSION").read_text(encoding="utf-8").strip()
        self.assertEqual(self.run_check(REPO, "--tag", "v" + version).returncode, 0)
        self.assertEqual(self.run_check(REPO, "--tag", "v" + version + ".1").returncode, 1)


if __name__ == "__main__":
    os.environ.setdefault("PYTHONDONTWRITEBYTECODE", "1")
    unittest.main()
