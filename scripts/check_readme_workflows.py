#!/usr/bin/env python3
#==============================================================================
# Copyright (c) 2026 Kritva Robotics Private Limited.
# SPDX-License-Identifier: Apache-2.0
#
# File        : check_readme_workflows.py
# Description : Check that README.md states the real number of CI workflows and names each one.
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
"""Check README.md's CI workflow statement against .github/workflows.

  check_readme_workflows.py [README.md] [--root DIR]

Implemented checks, and nothing more: README.md contains the sentence
"CI runs <N> [separate] workflows" exactly once, <N> (a digit string or an
English number word up to twenty) equals the number of *.yml and *.yaml
files in .github/workflows, and every workflow file is named in README.md in
backticks, either by its file name or by its file name without the
extension. A PASS does not show that the README describes what a workflow
runs correctly; that is review work.
Exit 0 if it passes, 1 if not. Stdlib only.
"""
import argparse
import re
import sys
from pathlib import Path

WORDS = ["zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten", "eleven", "twelve",
         "thirteen", "fourteen", "fifteen", "sixteen", "seventeen", "eighteen", "nineteen", "twenty"]
CLAIM = re.compile(r"\bCI runs (\w+) (?:separate )?workflows\b")


def parse_count(token):
    """Return the integer a count token names, or None."""
    if token.isdigit():
        return int(token)
    token = token.lower()
    return WORDS.index(token) if token in WORDS else None


def workflow_files(root):
    wf = Path(root) / ".github" / "workflows"
    if not wf.is_dir():
        return []
    return sorted(p for p in wf.iterdir() if p.is_file() and p.suffix in (".yml", ".yaml"))


def check(readme, root):
    """Return a list of problems; empty means PASS."""
    text = Path(readme).read_text(encoding="utf-8")
    files = workflow_files(root)
    problems = []
    claims = CLAIM.findall(text)
    if len(claims) != 1:
        problems.append(f"expected exactly one 'CI runs <N> workflows' statement, found {len(claims)}")
    for token in claims:
        n = parse_count(token)
        if n is None:
            problems.append(f"workflow count '{token}' is not a number")
        elif n != len(files):
            problems.append(f"README says CI runs {token} workflows; .github/workflows has {len(files)}")
    for p in files:
        if f"`{p.name}`" not in text and f"`{p.stem}`" not in text:
            problems.append(f"workflow {p.name} is not named in README.md (`{p.name}` or `{p.stem}`)")
    return problems


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("readme", nargs="?", default="README.md")
    ap.add_argument("--root", default=".")
    args = ap.parse_args(argv)
    problems = check(args.readme, args.root)
    for p in problems:
        print(f"FAIL: {p}")
    if problems:
        return 1
    print(f"PASS: README names all {len(workflow_files(args.root))} workflows and states their number")
    return 0


if __name__ == "__main__":
    sys.exit(main())
