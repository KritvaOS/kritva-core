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
