# KF-CORE-R11 — Platform Security Contract (Interface Only)

## Status

DESIGN APPROVED (kritva-program D-253, 2026-12-31); implementation authorized by the Owner on 2026-12-31. Scope: `R11_SCOPE_CONFIRMATION.md`. Not implemented, not released.

### Direction note — 2026-12-23 (history; superseded on 2026-12-31 by the approval and go-ahead above)

Recorded from the Owner instruction of 2026-12-22 (17:20 UTC), audit finding KCI-X-04. The Owner's words: "Continue identity/authorization R11 as design phase only, with Motion first consumer."

- The design phase continues. No implementation is authorized: no header, source file, test, schema, test vector or release is started by this note.
- The first consumer is kritva-motion (Motion contract section 16, see Objective).
- The design-record acceptance criteria are open and are to be set by the Owner. `R11_ACCEPTANCE_CRITERIA.md` stays a proposal; this note approves nothing in it or in `R11_DESIGN_CONSULT.md`.
- No status changes: the milestone stays DESIGN PHASE — PROPOSED and every R11 task stays PROPOSED (`planning/TASKS.md`).

## Objective

Give Kritva capabilities one shared, approved way to name *who* is making a request and to ask a platform-supplied verifier whether an identity assertion holds, without putting any security mechanism into Core.

Motion contract section 16.2 requires every submission to carry an identity assertion "in the format of the approved Kritva Core security contract". Skill contract sections 5.1 and 6.1 and Mind's cancellation authority depend on the same boundary. No such contract exists, so all three stay PROVISIONAL. R11 defines it.

## Core Architecture Principle

> Core defines the contract; the platform supplies the mechanism; each capability makes its own authorization decision.

## Baseline

R1.0 (`kritva-core-r1.0`, 1.0.0) is the baseline. Its compatibility, versioning, deprecation and API-evolution policies (`docs/compatibility/`) apply to everything R11 adds. Under the amendment of 2026-12-24 (`docs/compatibility/VERSIONING_POLICY.md` section 2A), Core is in its preview line at `0.1.0` and its first governed release is `2.0.0`, so R11 is released as a preview, not as 1.1.0: the Owner sets the next preview version in `VERSION` and the CMake project version before tagging, the tag is `v` + that version, and the additions are classified MINOR under section 3 of that policy. The R1.0 release record itself is unchanged.

## In Scope (proposed)

- A principal type: the identity a verifier established.
- An identity-assertion envelope: the claims a caller presents, in a shape Core defines and does not interpret beyond validation.
- A verifier platform-service interface, adapter-owned, with typed verification outcomes.
- A permission-identifier type (syntax only; meanings belong to consumers).
- An optional scope syntax, validated separately from authorization (Design Consult Q10). Decided at Scope Confirmation: not in this version, see `R11_SCOPE_CONFIRMATION.md`.
- A language-neutral, versioned representation of the envelope and outcomes, with a normative JSON encoding and positive and negative test vectors.
- API documentation, API inventory, API-surface snapshot, compatibility classification and requirements traceability for the additions.
- A security architecture review classified `SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED`, new SD-R11 decisions and threat-model updates.

## Explicit Exclusions

- Credentials, credential formats, credential storage or issuance.
- Cryptography of any kind, signature verification, key management or rotation.
- Authentication mechanisms, protocols or flows.
- Authorization decisions, RBAC, a policy engine or a global permission catalogue.
- Transport, framing, HTTP headers or any wire binding (each binding owner's; the Control Plane API owns its HTTP binding under kritva-program D-163).
- A JSON parser or serializer in Core production code.
- Any Core-owned thread, network client, cache, revocation service or background work.
- Any change to existing public interfaces, including `IPlatformAdapter` and `PlatformContext` (Design Consult Q12).
- Any claim that a verified principal is authorized, or that an assertion valid against the schema is trustworthy.
- SDK, Motion, Skill, Mind or Control Plane API changes. Consumers change only after the R11 release is approved, tagged and pinned.

## Quality Gates (proposed)

- R11 Design Approval — the Owner approves `R11_DESIGN_CONSULT.md` and `R11_ACCEPTANCE_CRITERIA.md` (a kritva-program decision). No implementation before it.
- R11 Scope Confirmation — PASS/APPROVED before R11-001.
- R11 API / Compatibility Review — PASS/FROZEN before tests and documentation beyond the approved boundary.
- R11 Security Architecture Review — `SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED`; required before R11-005 acceptance.
- Security Owner review (kritva-program D-032) — required before the Release Gate.
- R11 Integration Freeze — PASS/HONORED before final validation.
- R11 Release Gate — PASS before creating the release tag.

## Planned Effort

**11–15 engineering-days (estimate)**; program planning weight 8 [6–10] (D-232). Actual effort is recorded only with evidence.

## Release Target

The next Core preview version, set by the Owner in `VERSION` before tagging, with the tag `v` + that version (`docs/compatibility/VERSIONING_POLICY.md` section 2A), subject to the Release Gate. Not `1.1.0` or `kritva-core-r1.1`, which section 2A rules out.
