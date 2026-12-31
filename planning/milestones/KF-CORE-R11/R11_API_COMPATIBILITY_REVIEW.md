# KF-CORE-R11 — API / Compatibility Review

## Status

**AWAITING REVIEW.** This record is prepared for the reviewer. It holds no verdict, and the contract is not frozen.

## Purpose

Decide whether the R11 contract, in C++ and in JSON, may be frozen for the release candidate.

## What Changed Since the Baseline

Baseline: `main` at `637948c`, before the first R11 implementation pull request.

- `git diff 637948c HEAD -- tests/compat/api_surface.snapshot` contains additions only: no existing public declaration is removed or changed.
- `include/kritva/core/core.hpp` gains five `#include` lines. No other existing header changes, so `ErrorCode`, `IPlatformAdapter` and `PlatformContext` are as they were.
- `VERSION`, the CMake package and its version rule are unchanged.

## Compatibility Classification

New headers and new types with new names: **Compatible, MINOR** (`docs/compatibility/VERSIONING_POLICY.md` section 3). R11 ships as the next Core preview under section 2A, which carries no stable compatibility promise.

## Contract Under Review

| Element | Header or file | Page |
|---|---|---|
| `IdentityAssertion`, its limits and format version | `security/identity_assertion.hpp` | `docs/api/security/IDENTITY_ASSERTION.md` |
| `Principal`, `PrincipalKind` | `security/principal.hpp` | `docs/api/security/IDENTITY_VERIFIER.md` |
| `VerificationOutcome`, `VerificationRejection`, `VerificationResult`, `VerificationContext`, `ClaimsEvaluation`, `evaluate_claims()` | `security/verification.hpp` | `docs/api/security/IDENTITY_VERIFIER.md` |
| `IIdentityVerifier`, `VerifierDeclaration`, `RevocationDeclaration` | `security/identity_verifier.hpp` | `docs/api/security/IDENTITY_VERIFIER.md` |
| `PermissionId` | `security/permission_id.hpp` | `docs/api/security/PERMISSION_ID.md` |
| JSON form, format 0.1.0 | `docs/security/schema/identity-assertion.schema.json` | `docs/security/IDENTITY_ASSERTION_SPECIFICATION.md` |

## Details the Design Left Open

The approved design does not fix these. The implementation chose them, and the reviewer confirms or changes them.

1. Issuer, subject and audience are 1 to 255 visible ASCII characters; at most 16 audiences.
2. The envelope format has its own version, 0.1.0. While it is 0.x, another MINOR is rejected.
3. Unknown JSON members are rejected, as in the Motion, Skill and Mind contracts.
4. JSON times are RFC 3339 in UTC ending in `Z`, for the years 1970 to 2261.
5. A missing audience that is not acceptable is `AUDIENCE_MISMATCH` when the consumer names an expected audience and `INVALID` when it names none.
6. `declaration()` is a virtual member that states the clock skew and the revocation source, because Q5 and Q6 ask a verifier to report them, and whether the verifier detects replay (`detects_replay`), which the Owner asked for on 2026-12-31. A verifier that says nothing about replay counts as not detecting it. Adding a pure virtual member later would be incompatible.
7. The shared time and audience rules are a Core function, `evaluate_claims()`, and not only text.
8. An assertion that carries audiences is refused with `INVALID` when the consumer names no expected audience, unless the context sets `allow_any_audience`. Q7 does not say what happens in that case; the first implementation accepted the assertion. The Owner chose the refusal on 2026-12-31.

## Decisions Needed Before the Freeze

| Decision | Whose | State |
|---|---|---|
| Scope syntax: whether a permission can also name its target (Design Consult Q10) | Owner | DECIDED 2026-12-31: not in this version. Nothing in the contract contains one. See `R11_SCOPE_CONFIRMATION.md`. |
| Stability class: whether the `security/` headers become `stable` at the freeze or stay `experimental` for this preview | Reviewer | CHOSEN by the Owner on 2026-12-31: they stay `experimental`. No consumer has used them yet; Motion is the first. The contract can still be corrected after Motion uses it, and Motion gets no promise that it will not change. |
| Who does this review | Owner | CHOSEN 2026-12-31: the Owner, in the interim role of architecture reviewer (kritva-program D-047). It is recorded as not independent. |

These are choices, made at 12:47 UTC ("Agree with all four"). They are not the verdict of this review, which the reviewer gives separately below.

## Review Questions

- [ ] Does the contract contain everything in the confirmed scope, and nothing else (AC-R11-02)?
- [ ] Is every change additive (AC-R11-03)?
- [ ] Can a principal come only from a verifier, and never with a rejection (AC-R11-04)?
- [ ] Is every outcome and the operational failure distinguishable (AC-R11-05)?
- [ ] Do the time and audience rules match Design Consult Q5 and Q7 (AC-R11-06)?
- [ ] Do the specification, the schema and the vectors agree with the C++ types (AC-R11-07, AC-R11-08)?
- [ ] Is Core's production code free of new dependencies and background work (AC-R11-09)?
- [ ] Are the documentation, inventory and traceability complete (AC-R11-10)?

## Decision

| Item | Result |
|---|---|
| Reviewer | not yet recorded |
| Decision | not yet recorded |
| Freeze commit | not yet recorded |

Owner approval under kritva-program D-047 is not independent review.
