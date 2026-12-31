#!/usr/bin/env python3
#==============================================================================
# Copyright (c) 2026 Kritva Robotics Private Limited.
# SPDX-License-Identifier: Apache-2.0
#
# File        : check_security_docs.py
# Description : Mechanical audit of the security documentation and the per-task security-impact records.
#
# Component   : Kritva Core
# Module      : Audit
# Layer       : Core Foundation
#
# Requirements: CORE-SEC-001, CORE-SEC-002
# API         : CORE-API-SECURITY-DOCUMENTATION
#
# Author      : KritvaOS Core Team
# Created     : 05-10-2026
#==============================================================================
"""Audit docs/security/ and the R1.0 task evidence records: structure and consistency only.

Checks (deterministic, no network, standard library only):
  - the four security documents exist (SECURITY_ARCHITECTURE, SECURITY_DECISIONS, TRUST_BOUNDARIES, THREAT_MODEL);
  - the decisions SD-R10-NN and SD-R11-NN in SECURITY_DECISIONS.md are unique, contiguous from 01 and each referenced by
    THREAT_MODEL.md;
  - SECURITY_ARCHITECTURE.md records the R1.0 classification and the R1.0 security review record exists with exactly one
    classification (SECURITY IMPACT: NONE, DOCUMENTATION ONLY or ARCHITECTURE REVIEW REQUIRED);
  - every accepted KF-CORE-R10 task record carries exactly one valid `**SECURITY IMPACT: ...**` classification in its
    Implementor Evidence section;
  - SECURITY_ARCHITECTURE.md records the R11 classification, the R11 security review record exists and is classified
    ARCHITECTURE REVIEW REQUIRED, and every row of the evidence table in the KF-CORE-R11 task manifest names one task and
    carries exactly one valid classification.
The audit validates that the classification is recorded consistently, never whether the engineering judgment behind it is right.
Exit status 0 when clean, 1 when any error is found. `--self-test` proves the audit detects deliberate defects.
"""
import argparse
import glob
import os
import re
import shutil
import sys
import tempfile

DOCS = ("SECURITY_ARCHITECTURE.md", "SECURITY_DECISIONS.md", "TRUST_BOUNDARIES.md", "THREAT_MODEL.md")
CLASSES = ("NONE", "DOCUMENTATION ONLY", "ARCHITECTURE REVIEW REQUIRED")
CLASS_RE = re.compile(r"\*\*SECURITY IMPACT: ([A-Z ]+)\*\*")
REVIEW = os.path.join("planning", "milestones", "KF-CORE-R10", "R10_SECURITY_REVIEW.md")
TASKS = os.path.join("planning", "milestones", "KF-CORE-R10", "tasks")
R11_REVIEW = os.path.join("planning", "milestones", "KF-CORE-R11", "R11_SECURITY_REVIEW.md")
R11_MANIFEST = os.path.join("planning", "milestones", "KF-CORE-R11", "TASK_MANIFEST.md")
R11_CLASS = "ARCHITECTURE REVIEW REQUIRED"


def read(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def audit(root):
    errors = []
    sec = os.path.join(root, "docs", "security")
    texts = {}
    for name in DOCS:
        path = os.path.join(sec, name)
        if os.path.isfile(path):
            texts[name] = read(path)
        else:
            errors.append(f"docs/security/{name} is missing")
    decisions, threat = texts.get("SECURITY_DECISIONS.md", ""), texts.get("THREAT_MODEL.md", "")
    for series in ("SD-R10", "SD-R11"):
        ids = re.findall(r"\*\*" + series + r"-(\d+)\*\*", decisions)
        if not ids:
            errors.append(f"SECURITY_DECISIONS.md records no {series} decision")
            continue
        for i in sorted(set(ids)):
            if ids.count(i) > 1:
                errors.append(f"{series}-{i} is defined more than once in SECURITY_DECISIONS.md")
        numbers = sorted(int(i) for i in set(ids))
        if numbers != list(range(1, len(numbers) + 1)):
            errors.append(f"the {series} decisions are not contiguous from 01: {', '.join(f'{n:02d}' for n in numbers)}")
        for i in sorted(set(ids)):
            if f"{series}-{i}" not in threat:
                errors.append(f"{series}-{i} is not referenced by THREAT_MODEL.md")
    arch = texts.get("SECURITY_ARCHITECTURE.md", "")
    if arch and not re.search(r"R1\.0 security-impact classification", arch):
        errors.append("SECURITY_ARCHITECTURE.md does not record the R1.0 security-impact classification")
    if arch and not re.search(r"^## R11 security-impact classification$", arch, flags=re.M):
        errors.append("SECURITY_ARCHITECTURE.md does not record the R11 security-impact classification")
    review = os.path.join(root, REVIEW)
    if not os.path.isfile(review):
        errors.append(f"{REVIEW.replace(os.sep, '/')} is missing")
    else:
        found = CLASS_RE.findall(read(review))
        if len(found) != 1 or found[0] not in CLASSES:
            errors.append(f"the R1.0 security review must carry exactly one valid classification, found {found}")
    checked = 0
    for path in sorted(glob.glob(os.path.join(root, TASKS, "*", "ACCEPTANCE_CRITERIA.md"))):
        text = read(path)
        if not re.search(r"^Status: ACCEPTED\s*$", text, flags=re.M):
            continue
        checked += 1
        evidence = text.split("## Implementor Evidence", 1)[1] if "## Implementor Evidence" in text else ""
        evidence = evidence.split("## Reviewer Decision", 1)[0]
        found = CLASS_RE.findall(evidence)
        rel = os.path.relpath(path, root).replace(os.sep, "/")
        if len(found) != 1:
            errors.append(f"{rel} records {len(found)} security-impact classifications (exactly one is required)")
        elif found[0] not in CLASSES:
            errors.append(f"{rel} records the invalid security-impact classification '{found[0]}'")
    r11_errors, r11_checked = audit_r11(root)
    return errors + r11_errors, checked + r11_checked


def audit_r11(root):
    """The R11 review record and the evidence table of the R11 task manifest."""
    errors, checked = [], 0
    review = os.path.join(root, R11_REVIEW)
    if not os.path.isfile(review):
        errors.append(f"{R11_REVIEW.replace(os.sep, '/')} is missing")
    elif CLASS_RE.findall(read(review)) != [R11_CLASS]:
        errors.append(f"the R11 security review must carry exactly one classification, SECURITY IMPACT: {R11_CLASS}")
    manifest = os.path.join(root, R11_MANIFEST)
    text = read(manifest) if os.path.isfile(manifest) else ""
    table = text.split("## Evidence", 1)[1] if "## Evidence" in text else ""
    if not table:
        errors.append(f"{R11_MANIFEST.replace(os.sep, '/')} has no Evidence section")
    seen = set()
    for task, rest in re.findall(r"^\|\s*(KF-CORE-R11-\d{3})\s*\|(.*)$", table, flags=re.M):
        checked += 1
        if task in seen:
            errors.append(f"{task} has more than one evidence row")
        seen.add(task)
        found = CLASS_RE.findall(rest)
        if len(found) != 1 or found[0] not in CLASSES:
            errors.append(f"{task} must record exactly one valid security-impact classification, found {found}")
    if table and not seen:
        errors.append("the R11 evidence table lists no task")
    return errors, checked


def _edit(tmp, rel, old, new):
    path = os.path.join(tmp, rel)
    text = read(path)
    if re.search(old, text, flags=re.M) is None:
        raise SystemExit(f"self-test setup error: {old!r} not found in {rel}")
    with open(path, "w", encoding="utf-8") as f:
        f.write(re.sub(old, new, text, count=1, flags=re.M))


def self_test(root):
    sd, th, ar = "docs/security/SECURITY_DECISIONS.md", "docs/security/THREAT_MODEL.md", "docs/security/SECURITY_ARCHITECTURE.md"
    t1 = "planning/milestones/KF-CORE-R10/tasks/KF-CORE-R10-001/ACCEPTANCE_CRITERIA.md"
    t2 = "planning/milestones/KF-CORE-R10/tasks/KF-CORE-R10-002/ACCEPTANCE_CRITERIA.md"
    cases = [
        ("a missing security document", lambda t: os.remove(os.path.join(t, "docs/security/TRUST_BOUNDARIES.md")), "TRUST_BOUNDARIES.md is missing"),
        ("a duplicated decision id", lambda t: _edit(t, sd, r"\*\*SD-R10-02\*\*", "**SD-R10-01**"), "defined more than once"),
        ("a gap in the decision ids", lambda t: _edit(t, sd, r"\*\*SD-R10-07\*\*", "**SD-R10-09**"), "not contiguous"),
        ("a decision the threat model does not reference", lambda t: _edit(t, th, r"SD-R10-06", "SD-R10-0X"), "SD-R10-06 is not referenced"),
        ("a missing R1.0 architecture classification", lambda t: _edit(t, ar, "R1.0 security-impact classification", "R1.0 notes"), "R1.0 security-impact classification"),
        ("a missing security review record", lambda t: os.remove(os.path.join(t, "planning/milestones/KF-CORE-R10/R10_SECURITY_REVIEW.md")), "R10_SECURITY_REVIEW.md is missing"),
        ("a task record with no classification", lambda t: _edit(t, t2, r"\*\*SECURITY IMPACT: DOCUMENTATION ONLY\*\*", "no classification"), "records 0 security-impact"),
        ("a task record with two classifications", lambda t: _edit(t, t1, r"\*\*SECURITY IMPACT: NONE\*\*", "**SECURITY IMPACT: NONE** and **SECURITY IMPACT: DOCUMENTATION ONLY**"), "records 2 security-impact"),
        ("a task record with an invalid classification", lambda t: _edit(t, t1, r"\*\*SECURITY IMPACT: NONE\*\*", "**SECURITY IMPACT: PROBABLY FINE**"), "invalid security-impact"),
        ("a review record with two classifications", lambda t: _edit(t, "planning/milestones/KF-CORE-R10/R10_SECURITY_REVIEW.md", r"\*\*SECURITY IMPACT: DOCUMENTATION ONLY\*\*", "**SECURITY IMPACT: DOCUMENTATION ONLY** **SECURITY IMPACT: NONE**"), "exactly one valid classification"),
        ("a gap in the R11 decision ids", lambda t: _edit(t, sd, r"\*\*SD-R11-11\*\*", "**SD-R11-13**"), "the SD-R11 decisions are not contiguous"),
        ("an R11 decision the threat model does not reference", lambda t: _edit(t, th, r"SD-R11-08", "SD-R11-0X"), "SD-R11-08 is not referenced"),
        ("a missing R11 architecture classification", lambda t: _edit(t, ar, "^## R11 security-impact classification", "## R11 notes"), "R11 security-impact classification"),
        ("a missing R11 security review record", lambda t: os.remove(os.path.join(t, R11_REVIEW)), "R11_SECURITY_REVIEW.md is missing"),
        ("an R11 review with a lower classification", lambda t: _edit(t, R11_REVIEW, r"\*\*SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED\*\*", "**SECURITY IMPACT: NONE**"), "the R11 security review must carry"),
        ("an R11 task row with no classification", lambda t: _edit(t, R11_MANIFEST, r"^(\| KF-CORE-R11-003 \|.*)\*\*SECURITY IMPACT: NONE\*\*", r"\1none"), "KF-CORE-R11-003 must record exactly one"),
        ("a repeated R11 task row", lambda t: _edit(t, R11_MANIFEST, r"^\| KF-CORE-R11-003 \|(.*SECURITY IMPACT)", r"| KF-CORE-R11-002 |\1"), "KF-CORE-R11-002 has more than one"),
    ]
    failures = 0
    for label, mutate, expected in cases:
        tmp = tempfile.mkdtemp(prefix="secdocs_selftest_")
        try:
            os.makedirs(os.path.join(tmp, "docs"))
            shutil.copytree(os.path.join(root, "docs", "security"), os.path.join(tmp, "docs", "security"))
            for milestone in ("KF-CORE-R10", "KF-CORE-R11"):
                shutil.copytree(os.path.join(root, "planning", "milestones", milestone), os.path.join(tmp, "planning", "milestones", milestone))
            mutate(tmp)
            errors, _ = audit(tmp)
            if not any(expected in e for e in errors):
                print(f"[security-docs] SELF-TEST FAILED: the audit did not detect {label}")
                failures += 1
        finally:
            shutil.rmtree(tmp, ignore_errors=True)
    errors, _ = audit(root)
    if errors:
        print("[security-docs] SELF-TEST FAILED: the real records have errors")
        failures += 1
    if failures == 0:
        print(f"[security-docs] self-test passed: {len(cases)} deliberate defects detected")
    return failures


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--root", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    root = os.path.abspath(args.root)
    if args.self_test:
        return 1 if self_test(root) else 0
    errors, checked = audit(root)
    for e in errors:
        print(f"[security-docs] ERROR: {e}")
    print(f"[security-docs] {checked} task record(s) checked, {len(errors)} error(s)")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
