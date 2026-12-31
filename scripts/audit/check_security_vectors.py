#!/usr/bin/env python3
#==============================================================================
# Copyright (c) 2026 Kritva Robotics Private Limited.
# SPDX-License-Identifier: Apache-2.0
#
# File        : check_security_vectors.py
# Description : Checks the identity-assertion JSON Schema and that every conformance vector agrees with it.
#
# Component   : Kritva Core
# Module      : Audit
# Layer       : Core Foundation
#
# Requirements: CORE-SECIF-007
# API         : CORE-API-SECURITY-VECTORS
#
# Author      : KritvaOS Core Team
# Created     : 31-12-2026
#==============================================================================
"""Check docs/security/schema/identity-assertion.schema.json against Draft 2020-12 and the conformance vectors.

For each vector the schema must accept or reject the assertion exactly as `schema_valid` says, and a vector that expects
anything but MALFORMED must be schema-valid. Needs jsonschema, as status-schema-check does (CI: requirements-status.txt).
What the vectors expect from the C++ types is checked by tests/contract/identity_vectors_test.cpp.
Exit status 0 when clean, 1 when a check fails, 2 when jsonschema is not installed.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SCHEMA = ROOT / "docs" / "security" / "schema" / "identity-assertion.schema.json"
VECTORS = ROOT / "tests" / "security" / "vectors" / "identity-assertion-vectors.json"


def check(schema, vectors, validator):
    validator.check_schema(schema)
    accepts = validator(schema).is_valid
    errors = []
    for vector in vectors:
        if "assertion_text" in vector:
            try:
                valid = accepts(json.loads(vector["assertion_text"]))
            except ValueError:
                valid = False
        else:
            valid = accepts(vector["assertion"])
        if valid != vector["schema_valid"]:
            errors.append(f"{vector['id']}: schema_valid is {vector['schema_valid']} but the schema says {valid}")
        if not valid and vector["expected"] != {"outcome": "MALFORMED"}:
            errors.append(f"{vector['id']}: the schema rejects it but the vector does not expect MALFORMED")
    return errors


def main():
    try:
        from jsonschema import Draft202012Validator
    except ImportError:
        print("[security-vectors] jsonschema is not installed (CI uses 4.26.0). In a virtualenv: python3 -m pip install jsonschema==4.26.0")
        return 2
    schema = json.loads(SCHEMA.read_text(encoding="utf-8"))
    vectors = json.loads(VECTORS.read_text(encoding="utf-8"))["vectors"]
    errors = check(schema, vectors, Draft202012Validator)
    for error in errors:
        print(f"[security-vectors] ERROR: {error}")
    print(f"[security-vectors] {len(vectors)} vectors checked against the schema, {len(errors)} error(s)")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
