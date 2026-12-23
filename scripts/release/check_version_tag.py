#!/usr/bin/env python3
#==============================================================================
# Copyright (c) 2026 Kritva Robotics Private Limited.
# SPDX-License-Identifier: Apache-2.0
#
# File        : check_version_tag.py
# Description : Check that the declared versions agree and that a v* release tag equals v + VERSION.
#
# Component   : Kritva Core
# Module      : Release
# Layer       : Development Infrastructure
#
# Requirements: N/A - audit finding KCI-CORE-04 (Owner decision: VERSION-to-tag consistency check)
# API         : Command-line check
#
# Author      : KritvaOS Core Team
# Created     : 23-12-2026
#==============================================================================
"""Check the version declared in this repository, and a release tag against it.

  check_version_tag.py [--root DIR] [--tag NAME | --github-ref REF]

Always checked (every push and pull request):
  * VERSION holds one line MAJOR.MINOR.PATCH (digits only);
  * the CMake project version in CMakeLists.txt, project(kritva-core VERSION ...), equals VERSION;
  * every "library at version X.Y.Z" statement in README.md equals VERSION;
  * every find_package(kritva_core <request> ...) example in README.md is a request the installed package accepts
    under docs/compatibility/VERSIONING_POLICY.md section 6 (same MAJOR, requested <= VERSION).

Checked only when a tag is given (--tag NAME, or --github-ref refs/tags/NAME as on a tag push):
  * a tag whose name starts with "v" must be exactly "v" + VERSION (v0.1.0 for VERSION 0.1.0).
  * a tag whose name does not start with "v" is not checked and the check says so. These are the history tags
    kritva-core-r0.2 to kritva-core-r1.0, named under the kritva-core-r* rule of VERSIONING_POLICY.md; they were
    created before this check and are left as they are. A --github-ref that is not a tag (a branch or a pull
    request ref) also skips the tag check.

The check reads files only; it never creates, moves or deletes a tag. Stdlib only.
Exit 0 if every check passes, 1 if one fails, 2 on a usage error.
"""
import argparse
import re
import sys
from pathlib import Path

SEMVER = re.compile(r"^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)$")
CMAKE_PROJECT = re.compile(r"^\s*project\(\s*kritva-core\s+VERSION\s+([^\s)]+)", re.MULTILINE)
README_STATEMENT = re.compile(r"library at version ([0-9][0-9A-Za-z.+-]*[0-9A-Za-z])")
README_FIND_PACKAGE = re.compile(r"find_package\(\s*kritva_core\s+([0-9][0-9.]*)")
TAG_PREFIX = "v"


def _parts(version):
    return tuple(int(x) for x in version.split("."))


def accepts(installed, request):
    """True when an installed package at `installed` satisfies find_package(kritva_core <request>) (same MAJOR,
    installed >= requested; a shorter request is padded with zeros)."""
    inst = _parts(installed)
    req = _parts(request)
    req = req + (0,) * (3 - len(req))
    return req[0] == inst[0] and req <= inst


def declared_problems(root):
    """Problems with the declared versions; returns (version or None, problems)."""
    root = Path(root)
    problems = []
    version_file = root / "VERSION"
    if not version_file.is_file():
        return None, ["VERSION file not found"]
    lines = version_file.read_text(encoding="utf-8").splitlines()
    if len(lines) != 1 or not SEMVER.match(lines[0]):
        return None, [f"VERSION must be one line MAJOR.MINOR.PATCH, found {version_file.read_text(encoding='utf-8')!r}"]
    version = lines[0]

    cmake_file = root / "CMakeLists.txt"
    if not cmake_file.is_file():
        problems.append("CMakeLists.txt not found")
    else:
        found = CMAKE_PROJECT.findall(cmake_file.read_text(encoding="utf-8"))
        if len(found) != 1:
            problems.append(f"CMakeLists.txt: expected one project(kritva-core VERSION ...), found {len(found)}")
        elif found[0] != version:
            problems.append(f"CMakeLists.txt project version {found[0]} differs from VERSION {version}")

    readme = root / "README.md"
    if readme.is_file():
        text = readme.read_text(encoding="utf-8")
        for stated in README_STATEMENT.findall(text):
            if stated != version:
                problems.append(f"README.md says 'library at version {stated}'; VERSION is {version}")
        for request in README_FIND_PACKAGE.findall(text):
            if not re.match(r"^[0-9]+(\.[0-9]+){0,2}$", request) or not accepts(version, request):
                problems.append(f"README.md example find_package(kritva_core {request}) is refused by an installed "
                                f"{version} (VERSIONING_POLICY.md section 6: same MAJOR, requested <= installed)")
    return version, problems


def tag_from_ref(ref):
    """The tag name of a GitHub ref such as refs/tags/v0.1.0, or None for a branch or pull request ref."""
    prefix = "refs/tags/"
    return ref[len(prefix):] if ref.startswith(prefix) else None


def tag_problems(tag, version):
    """Problems with a release tag; returns (checked, problems)."""
    if not tag.startswith(TAG_PREFIX):
        return False, []
    expected = TAG_PREFIX + version
    if tag != expected:
        return True, [f"tag {tag} does not match VERSION {version}: a v* release tag must be {expected}"]
    return True, []


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--root", default=".", help="repository root (default: current directory)")
    group = ap.add_mutually_exclusive_group()
    group.add_argument("--tag", help="tag name to check, for example v0.1.0")
    group.add_argument("--github-ref", help="a GitHub ref; only refs/tags/<name> is checked as a tag")
    args = ap.parse_args(argv)

    version, problems = declared_problems(args.root)
    tag = args.tag
    if args.github_ref is not None:
        tag = tag_from_ref(args.github_ref)
        if tag is None:
            print(f"[version-check] {args.github_ref} is not a tag; tag check skipped")
    if tag == "":
        print("[version-check] empty tag name", file=sys.stderr)
        return 2
    if tag is not None and version is not None:
        checked, tproblems = tag_problems(tag, version)
        problems += tproblems
        if not checked:
            print(f"[version-check] tag {tag} does not start with '{TAG_PREFIX}'; not checked "
                  "(history tags such as kritva-core-r1.0 predate this check)")

    if problems:
        for p in problems:
            print(f"[version-check] FAIL: {p}", file=sys.stderr)
        return 1
    suffix = f"; tag {tag} matches" if tag is not None and tag.startswith(TAG_PREFIX) else ""
    print(f"[version-check] PASS: VERSION {version}, CMake project version and README agree{suffix}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
