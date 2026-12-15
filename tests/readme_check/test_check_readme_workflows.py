#!/usr/bin/env python3
#==============================================================================
# Copyright (c) 2026 Kritva Robotics Private Limited.
# SPDX-License-Identifier: Apache-2.0
#
# File        : test_check_readme_workflows.py
# Description : Regression tests for scripts/check_readme_workflows.py and for this repository's README.
#
# Component   : Kritva Core
# Module      : Documentation
# Layer       : Core Foundation
#
# Requirements: N/A - documentation tooling
# API         : N/A
#
# Author      : KritvaOS Core Team
# Created     : 15-12-2026
#==============================================================================
"""Regression tests for the README workflow-count check (KCI-CORE-06).

The last test runs the check on this repository's own README.md, so a workflow added or removed without a README
update fails here and in the readme-check workflow.
"""
import importlib.util
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
_spec = importlib.util.spec_from_file_location("check_readme_workflows", ROOT / "scripts" / "check_readme_workflows.py")
C = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(C)


class CheckReadmeWorkflows(unittest.TestCase):
    def run_check(self, text, workflows):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            wf = d / ".github" / "workflows"
            wf.mkdir(parents=True)
            for name in workflows:
                (wf / name).write_text("name: x\n")
            (d / "README.md").write_text(text)
            return C.check(d / "README.md", d)

    def test_matching_word_count_passes(self):
        self.assertEqual(self.run_check("CI runs two separate workflows: `a` and `b.yml`.", ["a.yml", "b.yml"]), [])

    def test_matching_digit_count_passes(self):
        self.assertEqual(self.run_check("CI runs 2 workflows: `a` and `b`.", ["a.yml", "b.yaml"]), [])

    def test_wrong_count_fails(self):
        problems = self.run_check("CI runs one separate workflows: `a`, `b`.", ["a.yml", "b.yml"])
        self.assertEqual(len(problems), 1)
        self.assertIn("has 2", problems[0])

    def test_unnamed_workflow_fails(self):
        problems = self.run_check("CI runs two workflows: `a`.", ["a.yml", "b.yml"])
        self.assertEqual(problems, ["workflow b.yml is not named in README.md (`b.yml` or `b`)"])

    def test_missing_statement_fails(self):
        self.assertTrue(self.run_check("Workflows: `a`.", ["a.yml"]))

    def test_two_statements_fail(self):
        self.assertTrue(self.run_check("CI runs one workflows `a`. CI runs one workflows.", ["a.yml"]))

    def test_non_number_fails(self):
        self.assertTrue(self.run_check("CI runs many workflows: `a`.", ["a.yml"]))

    def test_other_files_are_not_counted(self):
        self.assertEqual(self.run_check("CI runs one workflows: `a`.", ["a.yml", "notes.md"]), [])

    def test_this_repository_readme(self):
        self.assertEqual(C.check(ROOT / "README.md", ROOT), [])


if __name__ == "__main__":
    unittest.main()
