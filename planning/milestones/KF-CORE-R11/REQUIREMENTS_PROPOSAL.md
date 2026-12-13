# KF-CORE-R11 — Requirements Proposal

The following IDs are proposed. They become authoritative only when the corresponding task evidence is accepted and root `REQUIREMENTS.md` traceability is reconciled.

| Requirement | Proposed meaning | Primary task |
|---|---|---|
| CORE-SECIF-001 | Define a principal type that only a successful verification produces. | R11-001 |
| CORE-SECIF-002 | Define a versioned identity-assertion envelope of claims that is not a credential. | R11-001 |
| CORE-SECIF-003 | Define an adapter-owned verifier platform-service interface with no Core-owned thread or background work. | R11-001 |
| CORE-SECIF-004 | Define typed verification outcomes, kept separate from operational failures and from `ErrorCode`. | R11-001 |
| CORE-SECIF-005 | Define expiry, not-before and audience semantics on a supplied clock. | R11-001 |
| CORE-SECIF-006 | Define a permission-identifier type with syntax validation only. | R11-001 |
| CORE-SECIF-007 | Publish a language-neutral, versioned representation with a normative JSON Schema and test vectors. | R11-002, R11-003 |
| CORE-SECIF-008 | Keep the contract additive: no change to existing public declarations or `IPlatformAdapter`. | R11-004 |
| CORE-SEC-002 | Assess the security impact of the R1.1 trust-boundary contract without introducing a security mechanism. | R11-005 |

## Traceability Rule

Every accepted requirement is traced to a header, a test and an API document before the Release Gate, as for R1.0.
