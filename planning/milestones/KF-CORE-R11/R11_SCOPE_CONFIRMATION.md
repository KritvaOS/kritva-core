# KF-CORE-R11 — Scope Confirmation

## Decision

**Prepared for the Owner. Merging this record into `main` confirms the scope below.**

Basis: the Owner approved the design record and the acceptance criteria in kritva-program D-253 (2026-12-31 10:53 UTC, "Yes to PR and all four") and gave the separate go-ahead to build that D-253 asks for (2026-12-31 11:07 UTC, "Yes, start building"). Owner approval under kritva-program D-047 is not independent review.

## In Scope

What `R11_DESIGN_CONSULT.md` Q1 lists, and nothing else:

- a principal type (issuer, subject and kind: service, operator or device) that only a successful verification produces;
- an identity-assertion envelope of claims, with structural validation;
- a verifier interface that the integrator implements, typed verification outcomes, and the verification context (clock and audience) it is given;
- a permission-identifier type, syntax only;
- a language-neutral specification, a JSON Schema (Draft 2020-12) and positive and negative test vectors;
- the API documentation, inventory, surface snapshot, requirements, security decisions and threat model for these additions.

## Out of Scope

Everything under "Explicit Exclusions" in `MILESTONE.md`. In particular: no authentication mechanism, credential, signature or key; no authorization decision; no JSON, cryptography, network or thread dependency in Core production code; no change to an existing public declaration, `ErrorCode`, `IPlatformAdapter` or `PlatformContext`; no consumer change.

## Decided: no scope syntax in this version (Design Consult Q10)

R11 defines no scope syntax: a permission identifier names an operation and never its target, such as one joint. The Owner decided this on 2026-12-31 (11:52 UTC, "Yes to both", where the first of the two questions was "leave targets, such as one joint, out of permission names for now?"). No header, schema or test vector contains one, so nothing changes in what is already built.

Reason: Motion, the first consumer, evaluates permission on the operation and the target (Motion contract 16.3), and its command already carries the target as its own field (`target`, sections 4 and 5.1), so it does not need the target inside the permission. This is the case for which Design Consult Q10 defers the syntax. It can be added later as a new type, which is a MINOR addition, and that needs its own Owner decision.

## Version and Tag

R11 ships as the next Core preview under section 2A of `docs/compatibility/VERSIONING_POLICY.md`. The Owner sets the version in `VERSION` and the CMake project version before tagging, and the tag is `v` + that version. No implementation pull request changes `VERSION` or creates a tag.

New headers are classed `experimental` in `docs/compatibility/API_INVENTORY.md` until the API / Compatibility Review freezes them.

## Implementation Order

One pull request at a time, each merged by the Owner:

| Order | Task | Content | Criteria it contributes to |
|---:|---|---|---|
| 1 | Scope Confirmation | This record and the approval status | AC-R11-01 |
| 2 | R11-001 (part 1) | Permission identifier, identity-assertion envelope and its structural validation | AC-R11-02, 03, 09, 10 |
| 3 | R11-001 (part 2) | Principal, outcomes, verification context, claim evaluation and the verifier interface | AC-R11-02 to 06, 09, 10 |
| 4 | R11-002, R11-003 | Specification, JSON Schema, test vectors and the tests that compare them with the C++ types | AC-R11-07, 08 |
| 5 | R11-004, R11-005 | API / Compatibility Review record, SD-R11 decisions, threat model, trust boundaries and the security-docs audit for R11 | AC-R11-03, 10, 11; input to AC-R11-12 |
| 6 | R11-006 | Full validation of the release candidate | AC-R11-13; input to the Release Gate |

Each pull request updates the requirement rows, the API inventory and page, the surface snapshot and the changelog for what it adds, as section 3 of `docs/compatibility/VERSIONING_POLICY.md` requires.

## What Stays With the Owner

- Any later decision to add a scope syntax.
- Every review verdict: the API / Compatibility Review, the Integration Freeze, the Security Architecture Review, the Security Owner review (kritva-program D-032) and the Release Gate. An implementation pull request prepares the record; it never records a verdict.
- The preview version, the tag and the release.
