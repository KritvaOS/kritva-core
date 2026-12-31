# KF-CORE-R11 — Acceptance Criteria and Exit Conditions

## Status

**APPROVED** by the Owner on 2026-12-31 together with `R11_DESIGN_CONSULT.md` (kritva-program D-253). The criteria were fixed before any implementation, as kritva-program D-232 requires, and change only through a new approved version. AC-R11-01 is met by D-253; AC-R11-02 to AC-R11-13 are open.

## Milestone Acceptance Criteria

| ID | Criterion | Evidence |
|---|---|---|
| AC-R11-01 | The design record and these criteria are approved by the Owner, with the Security Owner answers to Design Consult Q2, Q3 and Q4 recorded | kritva-program decision record |
| AC-R11-02 | Public headers under `include/kritva/core/security/` define the principal, identity-assertion envelope, verifier interface, verification outcome and permission identifier (and the scope syntax if Q10 keeps it), and nothing outside the approved scope | Headers; API-surface snapshot diff |
| AC-R11-03 | No existing public declaration, `ErrorCode` value, `IPlatformAdapter` or `PlatformContext` member changes | `make api-surface-check` diff limited to additions; review record |
| AC-R11-04 | A principal can be produced only by a successful verification, and a rejection never carries a principal | Unit tests, including negative compile or API tests |
| AC-R11-05 | Each verification outcome and the operational-failure path is distinguishable and tested; an operational failure is never reported as success | Unit and contract tests with mock verifiers only |
| AC-R11-06 | Expiry, not-before and audience semantics match Design Consult Q5 and Q7, on a clock supplied through the existing clock contract | Unit tests with a test clock |
| AC-R11-07 | The language-neutral specification and the JSON Schema (Draft 2020-12) exist, are versioned with Core, and state that validity implies no trust and that the envelope is not a credential | `docs/security/` specification; schema file |
| AC-R11-08 | Positive and negative test vectors cover version compatibility, unknown fields, malformed input and every verification outcome; Core tests show the C++ types and the vectors agree | Vector files; test results |
| AC-R11-09 | Core production code gains no JSON, crypto, network or thread dependency, and no Core-owned background work | Repository audit; dependency review |
| AC-R11-10 | API documentation, API inventory, compatibility classification (MINOR) and requirements traceability are updated | `make traceability-check`, `api-docs-check`, `api-inventory-check`, `compat-policy-check` PASS |
| AC-R11-11 | SD-R11 decisions, the threat model and trust boundaries are updated, and the security-docs audit covers R11 | `make security-docs-check` PASS; `R11_SECURITY_REVIEW.md` |
| AC-R11-12 | The R11 Security Architecture Review passes with classification `SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED`, and the Security Owner review (D-032) is recorded | Review records |
| AC-R11-13 | Full validation passes: build, tests, coverage threshold, format, lint and all `make check` audits | CI runs on the release-candidate commit |

## Exit Conditions (Release Gate)

The release tag is created only when AC-R11-01 to AC-R11-13 are met and the API / Compatibility Review, Integration Freeze and Release Gate records are PASS. No consumer (Motion, Skill, Mind, the Control Plane API) pins the contract before the tag, and the tag approves no consumer's policy or implementation.

## Not Acceptance Evidence

Owner approval under D-047 is not independent review. Mock verifiers and test vectors show contract conformance only; they are not evidence of any authentication mechanism, any deployment, or physical or safety validation.
