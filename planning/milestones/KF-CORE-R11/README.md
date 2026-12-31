# KF-CORE-R11 — Planning Package

## Milestone

**KF-CORE-R11 — Platform Security Contract (Interface Only)**

## State

DESIGN APPROVED, IMPLEMENTATION AUTHORIZED. kritva-program D-232 registered the program row `PROPOSED-NEW-CORE-004` and the design phase. The Owner approved the design record (`R11_DESIGN_CONSULT.md`) and the acceptance criteria (`R11_ACCEPTANCE_CRITERIA.md`) in kritva-program D-253 and gave the separate go-ahead to build on 2026-12-31. `R11_SCOPE_CONFIRMATION.md` states what is built and in what order. Nothing here authorizes a release, a tag or a consumer change.

## Package Contents

- `MILESTONE.md` — objective, scope, exclusions, gates and release target.
- `R11_DESIGN_CONSULT.md` — the approved design record: architecture questions and decisions.
- `R11_SECURITY_ARCHITECTURE.md` — security classification, trust boundaries and threats to assess.
- `R11_SCOPE_CONFIRMATION.md` — confirmed scope, the open scope-syntax question and the implementation order.
- `R11_ACCEPTANCE_CRITERIA.md` — approved acceptance criteria and the R11 exit conditions.
- `REQUIREMENTS_PROPOSAL.md` — proposed requirement IDs.
- `TASK_MANIFEST.md` — proposed task order and estimates.

- `R11_API_COMPATIBILITY_REVIEW.md` and `R11_SECURITY_REVIEW.md` — review records prepared for the reviewer; both await review.

`R11_INTEGRATION_FREEZE.md` and `R11_RELEASE_GATE.md` are created when their gate is reached. The task evidence and security classifications are in `TASK_MANIFEST.md` instead of a `tasks/` directory.

## Architectural Position

R11 adds a technology-neutral, interface-only security contract to Core. Core defines the shared vocabulary and a verifier interface; platform adapters supply the mechanism; each consuming capability keeps its own authorization decisions. It is the separate architecture decision that `docs/security/SECURITY_DECISIONS.md` SD-R09-07 and SD-R10-05 require for anything security-related, scoped to an interface, and it introduces no security mechanism.

## Sources

- kritva-program `v2/DECISIONS.md`: D-228 (architecture direction, gap AG-10), D-230 (home of the security boundary), D-232 (this design phase).
- kritva-program `v2/proposals/ARCHITECTURE_GAP_CLOSURE_v1.1.md` section 10.
- kritva-motion `contract/MOTION_CONTRACT.md` section 16 (PROVISIONAL); kritva-skill `contract/SKILL_CONTRACT.md` sections 5.1 and 6.1 (PROVISIONAL); kritva-mind `contract/SEMANTICS.md` section 1 (cancellation authority).
- This repository: `docs/security/SECURITY_ARCHITECTURE.md`, `SECURITY_DECISIONS.md`, `TRUST_BOUNDARIES.md`, `THREAT_MODEL.md`; `docs/architecture/BOUNDARIES.md`; `include/kritva/core/platform/`.
