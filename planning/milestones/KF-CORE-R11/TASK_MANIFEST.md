# KF-CORE-R11 — Task Manifest

The Owner approved the design record and the acceptance criteria on 2026-12-31 (kritva-program D-253). `R11_SCOPE_CONFIRMATION.md` confirms the order and maps the tasks to pull requests.

| Task | Title | Est. | Dependency | Gate |
|---|---|---:|---|---|
| R11 Design Approval | Owner approval of design record and criteria (kritva-program decision) | — | D-232 | APPROVED |
| R11 Scope Confirmation | Confirm scope, Q10 and the tag convention | 0.5 ED | Design Approval | PASS / APPROVED |
| KF-CORE-R11-001 | Security contract types and verifier interface headers | 2–3 ED | Scope Confirmation | API review input |
| KF-CORE-R11-002 | Language-neutral specification and JSON Schema | 1.5–2 ED | R11-001 | API review input |
| R11 API / Compatibility Review | Freeze the R11 contract | 0.5 ED | R11-001, R11-002 | PASS / FROZEN |
| KF-CORE-R11-003 | Test vectors and contract tests (mock verifiers only) | 2–3 ED | API Review | Contract tests |
| KF-CORE-R11-004 | API documentation, inventory, surface snapshot, compatibility and traceability | 1.5–2 ED | R11-003 | Integration Freeze input |
| R11 Integration Freeze | Freeze R11 behaviour | 0.5 ED | R11-004 | PASS / HONORED |
| KF-CORE-R11-005 | Security architecture review, SD-R11 decisions, threat model, audit extension | 1–1.5 ED | Integration Freeze | Security review, Security Owner review |
| KF-CORE-R11-006 | Full validation and release candidate | 1–1.5 ED | R11-005 | Release Gate input |
| R11 Release Gate | Release the next Core preview (version set by the Owner) | 0.5 ED | R11-006 | PASS |

**Working estimate: 11–14.5 ED**, rounded to **11–15 ED** in `MILESTONE.md`; program planning weight 8 [6–10] (kritva-program D-232). Actual effort is recorded only with evidence.

## Evidence

What was built, for the reviews. A row is evidence offered, not acceptance: a task is ACCEPTED only when the Owner accepts it (`planning/TASKS.md`).

| Task | Commits | Evidence | Classification |
|---|---|---|---|
| KF-CORE-R11-001 | `7ebd724` (#55), `e9b1ef7` (#56) | Five headers under `include/kritva/core/security/`; `permission_id_test`, `identity_assertion_test`, `verification_test`, `identity_verifier_test`; surface snapshot with additions only | **SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED** |
| KF-CORE-R11-002 | `8ec129b` (#57) | `docs/security/IDENTITY_ASSERTION_SPECIFICATION.md`, `docs/security/schema/identity-assertion.schema.json` | **SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED** |
| KF-CORE-R11-003 | `8ec129b` (#57) | 81 vectors, 84 after the audience correction; `identity_vectors_test`; `scripts/audit/check_security_vectors.py` | **SECURITY IMPACT: NONE** |
| KF-CORE-R11-004 | in each pull request above, and the one that adds this table | Three maintained pages, API inventory, surface snapshot, requirement rows, `R11_API_COMPATIBILITY_REVIEW.md` (awaiting review) | **SECURITY IMPACT: DOCUMENTATION ONLY** |
| KF-CORE-R11-005 | the pull request that adds this table | SD-R11-01 to SD-R11-11, trust boundary, threat model, audit extension, `R11_SECURITY_REVIEW.md` (awaiting review) | **SECURITY IMPACT: DOCUMENTATION ONLY** |
