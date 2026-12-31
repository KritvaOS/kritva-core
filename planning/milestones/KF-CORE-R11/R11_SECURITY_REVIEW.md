# KF-CORE-R11 — Security Architecture Review

## Status

**AWAITING REVIEW.** This record is prepared for the reviewer. It holds no verdict, and nothing in it is a review result.

Two separate reviews are needed for AC-R11-12, and neither has been done:

1. the R11 Security Architecture Review;
2. the Security Owner review (kritva-program D-032).

## Classification (exactly one)

**SECURITY IMPACT: ARCHITECTURE REVIEW REQUIRED**

Rationale: R11 adds a public trust-boundary contract. It adds no mechanism, but consumers will base security decisions on its answers.

## What to Review

| Subject | Where |
|---|---|
| The decisions | `docs/security/SECURITY_DECISIONS.md`, SD-R11-01 to SD-R11-11 |
| The boundary | `docs/security/TRUST_BOUNDARIES.md`, "Identity verifier boundary" |
| The concerns and what remains open | `docs/security/THREAT_MODEL.md`, "R11 notes" |
| The C++ contract | `include/kritva/core/security/`, `docs/api/security/` |
| The JSON contract | `docs/security/IDENTITY_ASSERTION_SPECIFICATION.md` and its schema |

## Threats From the Planning Record

`R11_SECURITY_ARCHITECTURE.md` lists the threats to assess. The last column is what the implementation offers as evidence, not a finding.

| Threat | Decision | Evidence offered |
|---|---|---|
| A principal constructed without verification | SD-R11-04 | Compile-time tests in `tests/unit/identity_verifier_test.cpp` |
| An assertion valid against the schema treated as authenticated | SD-R11-02 | Statements in the header, the specification (section 1) and the schema description |
| An operational verifier failure treated as success | SD-R11-05 | `identity_verifier_test.cpp`; vector `cannot-decide` |
| A partial principal returned alongside a rejection | SD-R11-05 | `VerificationResult` holds one or the other; `tests/unit/verification_test.cpp` |
| Expiry on the wrong clock, or skew silently widened | SD-R11-06 | Clock-domain, boundary and overflow tests in `verification_test.cpp`; ten time vectors |
| Revocation assumed instant or universal | SD-R11-08 | `VerifierDeclaration::revocation`; specification section 3 |
| Audience omitted where the consumer needs it | SD-R11-07 | Refused by default; audience tests and vectors |
| The envelope used as a bearer credential | SD-R11-02, SD-R11-03 | No proof field; unknown members rejected (vector `unknown-member-proof`) |
| A permission identifier treated as a grant | SD-R11-09 | `tests/unit/permission_id_test.cpp` |
| The verifier reached through a changed `IPlatformAdapter` | SD-R11-10 | Surface snapshot: additions only |
| Test vectors that diverge from the C++ types | SD-R11-11 | `tests/contract/identity_vectors_test.cpp` |

## Questions for the Reviewer

- [ ] Do the decisions cover every threat above, and is any threat missing?
- [ ] Is it acceptable that a consumer which names no expected audience gets no audience comparison (SD-R11-07)? The approved design (Q7) says so. The risk is that a consumer forgets to name one.
- [ ] Is it acceptable that replay is left to the verifier and is reported as `INVALID`?
- [ ] Is it acceptable that `Principal` guards against mistakes only, not against hostile code in the same process (SD-R11-04)?
- [ ] Are the names limited well enough? Issuer, subject and audience are visible ASCII, up to 255 characters, so that they are safe to log and compare.
- [ ] Is any mechanism, credential or authorization decision introduced?

## Explicit Non-Authorization

Neither this record nor a later PASS authorizes an authentication mechanism, a credential or token format, signatures, key management, secure transport, a revocation service, an authorization policy or a consumer's implementation. Mock verifiers and test vectors are not evidence of any of them.

## Decision

| Item | Result |
|---|---|
| Security Architecture Review: reviewer | not yet recorded |
| Security Architecture Review: decision | not yet recorded |
| Security Owner review (D-032) | not yet recorded |
| Reviewed commit | not yet recorded |

Owner approval under kritva-program D-047 is not independent review.
